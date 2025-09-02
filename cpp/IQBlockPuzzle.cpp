#include <iostream>
    using namespace std;
#include <cstddef>
#include <stdarg.h>
#include <string.h>
#include <list>
#include <stdlib.h>

#define EMPTY_SQUARE ' '

int GLOB_solutions_count = 0;

class game_grid
{
public:
 
    int size_x;
    int size_y;
    int **game_squares;   // 2D array of ints (accessed [y][x] or [row][col])
 
    // Constructor
    game_grid( int p_size_x=0, int p_size_y=0, char init_element=EMPTY_SQUARE)
    {
        #ifdef DEBUG
        cout << "game_grid constructor" << endl;
        #endif

        //create and initialise 2D array
        if ((p_size_x>0) && (p_size_y>0))
            this->game_squares = this->create_d2_array( p_size_x, p_size_y );
        this->size_x       = p_size_x;
        this->size_y       = p_size_y;
    }

    // Distructor
    ~game_grid()
    {
        #ifdef DEBUG
        cout << "game_grid distructor" << endl;
        #endif
        this->delete_game_squares();
    }

    int **create_d2_array( int p_size_x, int p_size_y )
    {
        int **new_2d_array = new int*[p_size_y];
        for (int y=0; y<p_size_y; y++)
            new_2d_array[y] = new int[p_size_x];

        return new_2d_array;
    }

    void delete_game_squares()
    {
        for (int y=0; y < this->size_y; y++)
            delete[] game_squares[y];
        delete[] game_squares;
    }

    bool operator==(const game_grid &other) const 
    {
        #ifdef DEBUG
        cout << "game_grid ==" << endl;
        #endif

        if ((this->size_x != other.size_x) || 
            (this->size_y != other.size_y))
            return false;

        for (int y=0; y < this->size_y; y++)
            for (int x=0; x < this->size_x; x++)
                if (this->game_squares[y][x] != other.game_squares[y][x])
                    return false;

        return true;
    }

    // Print  to standard output
    void print_grid()
    {
        for (int y=0; y < this->size_y; y++)
        {
            for (int x=0; x < this->size_x; x++)
                if ((this->game_squares[y][x] == EMPTY_SQUARE) ||
                    (this->game_squares[y][x] == 0))
                    cout << ".";
                else
                    cout << (char)(this->game_squares[y][x]);
            cout << endl;
        }
        cout << endl;
    }

    // Reverse order of rows (flip on X axis)
    void flip_rows()
    {
        int *tmp_ptr;
        //cout << "game_grid flip_rows" << endl;

        for (int y=0, y2=(this->size_y)-1; y<(this->size_y/2); y++, y2--)
        {
            // Swap the row-pointers around.
            tmp_ptr = this->game_squares[y];
            this->game_squares[y] = this->game_squares[y2];
            this->game_squares[y2] = tmp_ptr;
        }
    }

    // Create new game_grid as an inverse (x swapped with y) of the old.
    void transpose()
    {
        // Transpose current game_grid onto new game_grid
        int **new_grid = this->create_d2_array( this->size_y, this->size_x );
        for (int y=0; y < this->size_y; y++)
            for (int x=0; x < this->size_x; x++)
                new_grid[x][y] = this->game_squares[y][x];

        // Assign new member variables
        this->delete_game_squares();
        this->game_squares = new_grid;
        int tmp_size_x = this->size_x;
        this->size_x = this->size_y;
        this->size_y = tmp_size_x; 
    }

    // Rotate row and column positions clockwise
    void rotate_CW()
    {
        this->flip_rows();
        this->transpose();
    }

    // Rotate row and column positions counter-clockwise
    void rotate_CCW()
    {
        this->transpose();
        this->flip_rows();
    }

};

class game_piece : public game_grid
{
public:
 
    char piece_id;
    char piece_name[20];
    bool has_reflect_symmetry;
    bool has_rotate_symmetry;

    // Constructor for game_piece
    game_piece( char p_piece_id, const char* p_piece_name, 
                int p_cols, int p_rows, ... )
    : game_grid( p_cols, p_rows )
    {
        va_list a_list;

        #ifdef DEBUG
        cout << "game_piece constructor" << endl;
        #endif
        va_start( a_list, p_rows  ); 
      
        for (int r=0; r<p_rows; r++)
        {
            const char* curr_row=va_arg( a_list, char* );
            for (int c=0; c<p_cols; c++)
            {
                int curr_square=(curr_row[c] == ' ') ? EMPTY_SQUARE : p_piece_id;
                this->game_squares[r][c] = curr_square;
            }
        }

        this->piece_id = p_piece_id;
        strcpy( this->piece_name, p_piece_name );

        // Make a temporary copy of this new piece
        game_piece* new_piece = (game_piece*) new game_grid();
        new_piece->game_squares = this->create_d2_array( p_cols, p_rows );
        new_piece->size_x = this->size_x;
        new_piece->size_y = this->size_y;
        for (int r=0; r<this->size_y; r++)
            for (int c=0; c<this->size_x; c++)
                new_piece->game_squares[r][c] = this->game_squares[r][c];

        // See if piece has rotation symmetry
        has_rotate_symmetry = false;

        new_piece->rotate_CW();
        new_piece->rotate_CW();
        if (*new_piece == *this)
            has_rotate_symmetry = true;

        new_piece->rotate_CW();
        new_piece->rotate_CW();

        // See if piece has reflection symmetry
        has_reflect_symmetry = false;

        // X-axis sym:
        new_piece->flip_rows();
        if (*new_piece == *this)
            has_reflect_symmetry = true;
        new_piece->flip_rows();

        // Y-axis sym:
        new_piece->rotate_CW();
        new_piece->flip_rows();
        if (*new_piece == *this)
            has_reflect_symmetry = true;
        new_piece->flip_rows();
        new_piece->rotate_CCW();

        // XY-axis sym:
        new_piece->flip_rows();
        new_piece->rotate_CCW();
        if (*new_piece == *this)
            has_reflect_symmetry = true;
        new_piece->rotate_CW();
        new_piece->flip_rows();

        // YX-axis sym:
        new_piece->flip_rows();
        new_piece->rotate_CW();
        if (*new_piece == *this)
            has_reflect_symmetry = true;
        new_piece->rotate_CCW();
        new_piece->flip_rows();

        delete new_piece;
    }

};

class iq_game_board : public game_grid
{
public:

    //static int total_solutions;

    iq_game_board( int p_size_x, int p_size_y, bool init_squares=true)
    : game_grid( p_size_x,  p_size_y )
    {
        #ifdef DEBUG
        cout << "iq_game_board constructor" << endl;
        #endif
        for (int r=0; r<this->size_y; r++)
            for (int c=0; c<this->size_x; c++)
                if (init_squares)
                    this->game_squares[r][c] = EMPTY_SQUARE;

    }
 
    // Compare 2 boards, allowing for any transformation (rotation and flip)
    bool operator==(const iq_game_board &other) const 
    {
        #ifdef DEBUG
        cout << "iq_game_board ==" << endl;
        #endif

        if ((this->size_x != other.size_x) || 
            (this->size_y != other.size_y))
            return false;

        iq_game_board* tmp_board = other.create_copy();

        for (int flip=0; flip<2; flip++)
        {
            for (int rotation=0; rotation<4; rotation++)
            {
                // Use the super-class's "==" function to compare boards
                if (*(game_grid*)this == *(game_grid*)tmp_board)
                {
                    delete tmp_board;
                    return true;
                }
                tmp_board->rotate_CW();
            }
            tmp_board->flip_rows();
        }
        delete tmp_board;
        return false;
    }


    // Make a new "deep" copy of grid with values copied.
    iq_game_board* create_copy() const
    {
        #ifdef DEBUG
        cout << "iq_game_board create_copy" << endl;
        #endif

        iq_game_board* new_board = new iq_game_board( this->size_x, this->size_y, false );

        for (int r=0; r<this->size_y; r++)
            for (int c=0; c<this->size_x; c++)
                new_board->game_squares[r][c] = this->game_squares[r][c];

        return new_board;
    }
    
    // Test if specified piece fits in this board
    bool does_piece_fit( game_piece* piece, int x_pos, int y_pos )
    {
        #ifdef DEBUG
        cout << "does_piece_fit" << endl;
        #endif

        if (((x_pos + piece->size_x) > this->size_x) || (x_pos < 0)) {
            cout << "does_piece_fit: Piece was outside board (columns)" << endl;
            return false;
        }
        if (((y_pos + piece->size_y) > this->size_y) || (y_pos < 0)) {
            cout << "does_piece_fit: Piece was outside board (rows)" << endl;
            return false;
        }

        for (int y=0; y < piece->size_y; y++)
            for (int x=0; x < piece->size_x; x++)
                if (piece->game_squares[y][x] != EMPTY_SQUARE)
                {
                    int boardPosX = x_pos+x;
                    int boardPosY = y_pos+y;
                    if (this->game_squares[boardPosY][boardPosX] != EMPTY_SQUARE)
                    {
                        #ifdef DEBUG
                        cout << "does_piece_fit: No, at y=" << boardPosX << 
                                ", y=" <<  boardPosY << ".  Piece=" <<
                                this->game_squares[boardPosY][boardPosX] << endl;
                        #endif
                        return false;
                    }
                }

        #ifdef DEBUG
        cout << "does_piece_fit: Yes: Piece " << piece->piece_name << " at (" <<
                x_pos << "," << y_pos << ")." << endl;
        #endif
        return true;

    }

    // Place piece onto board
    bool fit_piece( game_piece* piece, int x_pos, int y_pos )
    {
        int boardPosX, boardPosY;
        
        #ifdef DEBUG
        cout << "fit_piece" << endl;
        #endif

        for (int y=0; y < (piece->size_y); ++y)
        {
            for (int x=0; x < (piece->size_x); ++x)
            {
                #ifdef DEBUG
                cout << "x=" << x << ", y=" << y << endl;
                #endif
                if (piece->game_squares[y][x] != EMPTY_SQUARE)
                {                    
                    boardPosX = x_pos+x;
                    boardPosY = y_pos+y;
                    #ifdef DEBUG
                    cout << "boardPosX=" << boardPosX << ", boardPosY=" << boardPosY << endl;
                    #endif
                    this->game_squares[boardPosY][boardPosX] = piece->game_squares[y][x];
                }
            }
        }
	return true;
    }

    // Place piece onto board
    bool fit_pieces( game_piece** piece_list, 
                     std::list<iq_game_board>& solutions_found
                     )
    {
        int flip_max, rot_max;

        #ifdef DEBUG
        cout << "fit_pieces" << endl;
        #endif

        game_piece* curr_piece = piece_list[0];

        flip_max = (curr_piece->has_reflect_symmetry) ? 1 : 2;
        rot_max  = (curr_piece->has_rotate_symmetry)  ? 2 : 4;

        for (int flip=0; flip<flip_max; flip++)
        {
            for (int rotation=0; rotation<rot_max; rotation++)
            {
                for (int r=0; r < (this->size_y - curr_piece->size_y + 1); r++)
                {
                    for (int c=0; c < (this->size_x - curr_piece->size_x + 1); c++)
                    {
                        if (this->does_piece_fit( curr_piece, c, r))
                        {
                            iq_game_board* new_board = this->create_copy();
                            new_board->fit_piece( curr_piece, c, r);
                            //new_board->print_grid();

                            if (*(piece_list+1) == NULL)
                            {
                                // Check if this solution has already been found
                                int solution_exists = false;
                                for (std::list<iq_game_board>::iterator it=solutions_found.begin(); 
                                     it != solutions_found.end(); ++it)
                                {
                                    if (*it == *new_board)
                                    {
                                        solution_exists = true;
                                        break;
                                    }
                                }

                                // If the solution has not been found yet, output and record it!
                                if (!solution_exists)
                                {
                                    //const iq_game_board* b =  new_board->create_copy();
                                    solutions_found.push_front( *(new_board->create_copy()) );
                                    cout << "Solution: " << GLOB_solutions_count++ << endl;
                                    new_board->print_grid();
                                }
                            }
                            else
                            {
                                new_board->fit_pieces( (piece_list+1), solutions_found );
                            }
                            delete new_board;
                        }
                    }
                }
                curr_piece->rotate_CW();
            }
            curr_piece->flip_rows();
        }

        return true;
    }

};
 

#define NO_OF_PIECES 10;

int main()
{
    int p_ind=0;
    game_piece* game_pieces[10+1];

    game_pieces[p_ind++] = new game_piece( 'A', "Beige", 3, 5,
    "#  ",
    "#  ",
    "###",
    "  #",
    "  #"
    );

    game_pieces[p_ind++] = new game_piece( 'B', "Light Blue", 4, 2,
    "####",
    "##  "
    );

    game_pieces[p_ind++] = new game_piece( 'C', "Dark Green", 3, 2,
    "###",
    "  #"
    );

    game_pieces[p_ind++] = new game_piece( 'D', "Orange", 4, 3,
    "####",
    "  ##",
    "  ##"
    );

    game_pieces[p_ind++] = new game_piece( 'E', "Light Green", 2, 4, 
    "##",
    "##",
    "##",
    "##"
    );

    game_pieces[p_ind++] = new game_piece( 'F', "Dark Blue", 3, 3,
    "###",
    "  #",
    "  #"
    );

    game_pieces[p_ind++] = new game_piece( 'G', "Yellow", 2, 5,
    "##",
    "##",
    "# ",
    "# ",
    "# "
    );

    game_pieces[p_ind++] = new game_piece( 'H', "Brown", 3, 3,
    "## ",
    "###",
    "###"
    );

    game_pieces[p_ind++] = new game_piece( 'I', "Red", 3, 2,
    " ##",
    "###"
    );

    game_pieces[p_ind++] = new game_piece( 'J', "Purple", 4, 3,
    "####",
    "   #",
    "   #"
    );

    game_pieces[p_ind++] = NULL;

    std::list<iq_game_board> solutions_found;

    iq_game_board* game_board = new iq_game_board( 8, 8 );

    for (int i=0; i<10; i++)
    {
        cout << game_pieces[i]->piece_id << " (" << 
                game_pieces[i]->piece_name << "):" << endl;
        cout << "Has rotation symmetry: " << game_pieces[i]->has_rotate_symmetry <<
                "; Has reflection symmetry: " << game_pieces[i]->has_reflect_symmetry << endl;
        game_pieces[i]->print_grid();
    }

    // Try to fit all the pieces!!!
    game_board->fit_pieces( game_pieces, solutions_found );

    cout << "END." << endl;
    return 0;
}
