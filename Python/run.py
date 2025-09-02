import copy
import sys
import iq_board


BOARDSIZE_X = 8
BOARDSIZE_Y = 8

EMPTY_SQUARE = " "

game_pieces=[]

game_pieces.append(iq_board.GamePiece( "A", "Beige", [
    "#  ",
    "#  ",
    "###",
    "  #",
    "  #",
    ]))

game_pieces.append(iq_board.GamePiece( "B", "Light Blue", [
    "####",
    "##  ",
    ]))

game_pieces.append(iq_board.GamePiece( "C", "Dark Green", [
    "###",
    "  #",
    ]))

game_pieces.append(iq_board.GamePiece( "D", "Orange", [
    "####",
    "  ##",
    "  ##",
    ]))

game_pieces.append(iq_board.GamePiece( "E", "Light Green", [
    "##",
    "##",
    "##",
    "##",
    ]))

game_pieces.append(iq_board.GamePiece( "F", "Dark Blue", [
    "###",
    "  #",
    "  #",
    ]))

game_pieces.append(iq_board.GamePiece( "G", "Yellow", [
    "##",
    "##",
    "# ",
    "# ",
    "# ",
    ]))

game_pieces.append(iq_board.GamePiece( "H", "Brown", [
    "## ",
    "###",
    "###",
    ]))

game_pieces.append(iq_board.GamePiece( "I", "Red", [
    " ##",
    "###",
    ]))

game_pieces.append(iq_board.GamePiece( "J", "Purple", [
    "####",
    "   #",
    "   #",
    ]))

game_board = iq_board.IQGameBoard(BOARDSIZE_X, BOARDSIZE_Y)

# Output all pieces
for piece in game_pieces:
    print("{0}({1}):".format(piece.piece_name, piece.piece_id ))
    piece.print_grid()

GLOBAL_total_no_of_placings = 0
GLOBAL_solution_board_list = []

game_board.fit_pieces( game_pieces )

