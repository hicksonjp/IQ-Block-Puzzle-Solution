import copy
import sys

GLOBAL_total_no_of_placings = 0
GLOBAL_solution_board_list = []

EMPTY_SQUARE = " "

#
# Generalise Game Grid class
#
class GameGrid(object):
    
    game_squares = [[]]	# Squares on the grid. Access: game_squares[row][column]

    size_x = 0
    size_y = 0
 
    # Initialse board all game_squares set to specified string.
    def __init__(self, size_x=1, size_y=1, initElement=EMPTY_SQUARE ):
        # List Comprehension - Initialse 2D array with zeros
        self.game_squares = [[initElement for i in range(size_x)] for j in range(size_y)]
        self.size_x = len(self.game_squares[0])
        self.size_y = len(self.game_squares)

    def __eq__(self, game_grid2 ):
        #print("GameGrid: __equ__")
        if (self.size_x != game_grid2.size_x or
            self.size_y != game_grid2.size_y):
            return False;
        for r, robj in enumerate(self.game_squares):
            if game_grid2.game_squares[r] != robj:
                return False

        return True

    # Print to standard output
    def print_grid(self):
        for row in self.game_squares:
            for i in row:
                sys.stdout.write(i if i!=EMPTY_SQUARE else ".")
            sys.stdout.write("\n")
        sys.stdout.write("\n")

    # Transpose rows and columns of the grid
    def transpose(self):
        self.game_squares = [[row[i] for row in self.game_squares] for i in range(len(self.game_squares[0]))]
        self.size_x, self.size_y = self.size_y, self.size_x

    # Reverse order of rows (flip on X axis)
    def flip_rows(self):
        self.game_squares.reverse()

    # Rotate row and column positions clockwise
    def rotate_CW(self):
        self.flip_rows()
        self.transpose()

    # Rotate row and column positions counter-clockwise
    def rotate_CCW(self):
        self.transpose()
        self.flip_rows()

#
# Game Board class
#
class IQGameBoard(GameGrid):

    def __eq__(self, game_board2 ):
        #print("IQGameBoard: __eq__")
        game_board2_copy = copy.deepcopy(game_board2)
        for flip_piece in (0,1):
            for rotate_piece in (0,90,180,270):
                if super(IQGameBoard, self).__eq__(game_board2_copy) == True:
                    return True
                game_board2_copy.rotate_CW()
            game_board2_copy.flip_rows()

        return False

    # Make a new copy of grid with values copied.
    def __deepcopy__(self, memo):
        newIQGameBoard = IQGameBoard(len(self.game_squares), len(self.game_squares[0]))
        newIQGameBoard.game_squares = copy.deepcopy(self.game_squares)
        newIQGameBoard.size_x, newIQGameBoard.size_y = self.size_x, self.size_y
        return newIQGameBoard

    def does_piece_fit(self, piece, xPos, yPos):

        if (xPos+piece.size_x) > self.size_x or xPos < 0:
            #print("Point 1")
            return False
        if (yPos+piece.size_y) > self.size_y or yPos < 0:
            #print("Point 2"))
            return False

        # print("yPos,piece.size_y, self.size_y={0},{1}, {2}".format(yPos,piece.size_y,self.size_y))

        for yInd,yObj in enumerate(piece.game_squares):
            for xInd,xObj in enumerate(yObj):
                if xObj != EMPTY_SQUARE:
                    boardPosX, boardPosY = (xPos+xInd),(yPos+yInd)
                    #print("boardPosX, boardPosY={0},{1}".format(boardPosX, boardPosY))
                    if self.game_squares[boardPosY][boardPosX] != EMPTY_SQUARE:
                        #print("Point 3")
                        return False
        return True

    def fit_piece(self, piece, xPos, yPos):

        for yInd,yObj in enumerate(piece.game_squares):
            for xInd,xObj in enumerate(yObj):
                #print("Point 1 - ({0},{1}),({2},{3})".format(yPos,yInd,xPos,xInd))
                if xObj != EMPTY_SQUARE:
                    if self.game_squares[yPos+yInd][xPos+xInd] == EMPTY_SQUARE:
                        self.game_squares[yPos+yInd][xPos+xInd] = xObj
                    else:
                        print(("Not empty square! {0},{1}".format(yPos+yInd,xPos+xInd)))
                        self.print_grid()
                
    #
    # Main loop - Recursively look for solutions
    #   For the current piece (piece_list[0]), try to fit it into the board
    #   by fliping it, rotating it and trying every empty place (row and column) on
    #   the board.  If a fit is found, recursively call fit_pieces again with the 
    #   next piece in the list.
    #   If all the pieces have been used, then a solution was found!
    #
    def fit_pieces(self, piece_list, solutions_found=[] ):
    
        global GLOBAL_total_no_of_placings
        
        local_board = copy.deepcopy(self)
        curr_piece = piece_list[0]
        min_curr_piece_diam=min(curr_piece.size_x,curr_piece.size_y)
    
        # Try fliping the piece
        for flip_piece in (0,1):

            # Try rotating the piece in 90d increments
            for rotate_piece in (0,90,180,270):

                # Try all rows in the game board
                for r,rObj in enumerate(local_board.game_squares[0:-(curr_piece.size_y-1)]):

                    if EMPTY_SQUARE in rObj:

                        # Try all columns in the game board
                        for c,cObj in enumerate(rObj[0:-(curr_piece.size_x-1)]):
                
                            if curr_piece.piece_id == "A":
                                print(("Progress A: ({0},{1}).".format(r,c)))
                
                            if curr_piece.piece_id == "B":
                                print(("Progress B: ({0},{1}).".format(r,c)))
                
                            # Test if the piece fits.  If so, take a copy of the board
                            if local_board.does_piece_fit( curr_piece, c, r ) == True:
                                new_board = copy.deepcopy(local_board)
                                new_board.fit_piece( curr_piece, c, r )
                                GLOBAL_total_no_of_placings += 1
                
                                # if all the pieces have been used, we've solved it!
                                if len(piece_list) == 1:
                                    if new_board not in solutions_found:
                                        print(("Solution number {0}.  No of tries so-far={1}."\
                                              .format(len(solutions_found),GLOBAL_total_no_of_placings)))
                                        new_board.print_grid()
                                        solutions_found.append(new_board)

                                # ...otherwise, call this recursively with the next piece 
                                else:
                                    new_board.fit_pieces( piece_list[1:] )

                curr_piece.rotate_CW()

            curr_piece.flip_rows()
        
#
# Game Piece class
#
class GamePiece(GameGrid):

    piece_id = ""
    piece_name = ""
    
    # Make a new copy of grid with values copied.
    def __deepcopy__(self, memo):
        newGamePiece = IQGameBoard(len(self.game_squares), len(self.game_squares[0]))
        newGamePiece.game_squares = copy.deepcopy(self.game_squares)
        newGamePiece.size_x, newIQGameBoard.size_y = self.size_x, self.size_y
        newGamePiece.piece_id = self.piece_id
        newGamePiece.piece_name = self.piece_name
        return newIQGameBoard

    def __init__(self, pPieceId, pPieceName, pgame_squares ):
        vSizeX = max([len(i) for i in pgame_squares])
        vSizeY = len(pgame_squares)
        super( GamePiece, self ).__init__(vSizeX, vSizeY)
        for r,row in enumerate(pgame_squares):
            for c,obj in enumerate(row):
                self.game_squares[r][c] = (pPieceId if obj!=" " else EMPTY_SQUARE)
        self.piece_id = pPieceId
        self.piece_name = pPieceName


