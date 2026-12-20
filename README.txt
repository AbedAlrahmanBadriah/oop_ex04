============================================================
OOP1 - Exercise 4: Graphical Level Editor (SFML 3.1.0)
============================================================

1. Title
--------
Graphical Level Editor for the Digger-style Game (Exercise 4)


2. Student Details
------------------
Full Name: <FULL_NAME_HERE>
ID: <ID_HERE>


3. General Explanation
----------------------
This program is a standalone graphical level editor built with C++23 and
SFML 3.1.0 (Graphics and Main components only) as a console application.
It allows the user to design a single game level using a top toolbar and
a grid-based editing canvas below it, and to save or reload the level
using the fixed file "Board.txt" in the executable/working directory.

On startup:
- If "Board.txt" exists and is valid, the saved level is loaded directly.
- If "Board.txt" does not exist (or is malformed), the program prompts in
  the terminal for the board height (rows) and width (cols) and opens an
  empty board of that size.

The toolbar contains 10 buttons:
- 7 game object tools: Player (/), Monster (!), Diamond (D), Wall (#),
  Stone (@), Gift (+), and Empty (' ').
- 3 action buttons: Erase, Blank Page, and Save.


4. List of Files
----------------
include/Types.h           - Shared enums (ObjectType, ToolMode), GridPos, EditorState, constants, and helper declarations.
src/Types.cpp             - Implementations of objectToSymbol() and symbolToObject().
include/ResourceManager.h - Declares centralized single-owner loader for textures and UI font.
src/ResourceManager.cpp   - Loads the 6 object PNG textures and font.ttf once using relative paths under resources/.
include/GameObject.h      - Abstract base class for board objects (no SFML drawable members or inheritance).
src/GameObject.cpp        - Shared temporary-sprite drawing helper and createGameObject() factory function.
include/Player.h, src/Player.cpp   - Player ('/') derived from GameObject.
include/Monster.h, src/Monster.cpp - Monster ('!') derived from GameObject.
include/Diamond.h, src/Diamond.cpp - Diamond ('D') derived from GameObject.
include/Wall.h, src/Wall.cpp       - Wall ('#') derived from GameObject.
include/Stone.h, src/Stone.cpp     - Stone ('@') derived from GameObject.
include/Gift.h, src/Gift.cpp       - Gift ('+') derived from GameObject.
include/Board.h, src/Board.cpp     - 2D grid of unique_ptr<GameObject>, layout sizing, click/hover handling, drawing, and Board.txt load/save.
include/Button.h, src/Button.cpp   - Abstract base class for toolbar buttons with shared frame/label drawing helpers.
include/ObjectButton.h, src/ObjectButton.cpp - Toolbar button for placing any ObjectType (including Empty).
include/EraseButton.h, src/EraseButton.cpp   - Toolbar button that activates Erase mode.
include/ClearButton.h, src/ClearButton.cpp   - Toolbar button ("Blank Page") that requests clearing and resizing the board.
include/SaveButton.h, src/SaveButton.cpp     - Toolbar button ("Save") that requests saving to Board.txt.
include/Toolbar.h, src/Toolbar.cpp - Owns and lays out all 10 buttons and dispatches hover/click/draw polymorphically.
include/Controller.h, src/Controller.cpp - Main application loop using waitEvent() + visit(), terminal dimension prompts, window creation, and routing events/actions.
src/main.cpp              - Program entry point; initializes and runs Controller.
resources/*.png           - Transparent 128x128 sprite images for Player, Monster, Diamond, Wall, Stone, and Gift.
resources/font.ttf        - UI font (Verdana) loaded once by ResourceManager.
CMakeLists.txt            - Top-level build configuration (console app, SFML 3.1.0 Graphics+Main, MY_AUTHORS).


5. Main Data Structures
-----------------------
- std::vector<std::vector<std::unique_ptr<GameObject>>> (Board::m_grid):
  Represents the 2D board grid. Each occupied cell owns its concrete
  GameObject subclass via a base unique_ptr; empty cells hold nullptr.
- std::vector<std::unique_ptr<Button>> (Toolbar::m_buttons):
  Holds all 10 toolbar buttons polymorphically (7 ObjectButton, 1 EraseButton,
  1 ClearButton, 1 SaveButton).
- std::vector<sf::Texture> (ResourceManager::m_textures):
  Stores each object sprite texture exactly once, indexed by ObjectType
  (Player..Gift). GameObject and ObjectButton hold non-owning const pointers.
- EditorState:
  Stores the active ToolMode (Place/Erase), selected ObjectType, and pending
  action flags (requestSave, requestClear).
- GridPos / bool m_hasPlayer:
  Tracks the single Player position on the board for enforcing uniqueness.


6. Notable Algorithms
---------------------
- Dynamic window and cell sizing (Board::computeFittedCellSize / computeRecommendedWindowSize):
  Calculates the largest square cell size (floored, clamped between 16 and 64 px)
  that fits within MAX_CANVAS_WIDTH x MAX_CANVAS_HEIGHT (1280 x 720). Window
  width is at least MIN_WINDOW_WIDTH (960 px) so all 10 toolbar buttons fit on
  small boards.
- Screen-to-grid mapping (Board::screenToGrid):
  Translates window pixel coordinates relative to the centered board origin into
  row/col indices with bounds checks.
- Two-phase validated file loading (Board::loadFromFile):
  Reads and validates header dimensions (1..100, no trailing garbage), row count,
  line widths (stripping '\r', padding lines shorter than cols with spaces,
  rejecting lines longer than cols), symbol validity, and player uniqueness
  before clearing the existing board. Valid cells are rebuilt through the same
  createGameObject() factory used during interactive placement.
- Console input validation (Controller::promptSingleDimension):
  Loops until the user enters a whole number in 1..100 with no trailing garbage,
  recovering from non-numeric input via std::cin.clear() and std::cin.ignore().


7. Design
---------
Objects and responsibility division:
- ResourceManager owns all heavy SFML assets (6 textures + 1 font) and loads
  them once from relative paths under resources/.
- Board owns the grid state, placement/erase rules, hover preview state,
  coordinate mapping, and Board.txt serialization/deserialization.
- Toolbar owns the 10 Button objects, computes their layout across the top bar,
  and delegates hover, click, and drawing calls to each button.
- Controller manages the SFML window lifecycle, runs the event-driven
  waitEvent() + event->visit() loop with overloaded handle() methods, routes
  mouse events to Toolbar and Board, and executes pending requestSave /
  requestClear flags after each event. There is no switch statement on button
  type or object type in Controller.

Inheritance hierarchies:
- GameObject (abstract base)
    |-- Player
    |-- Monster
    |-- Diamond
    |-- Wall
    |-- Stone
    |-- Gift
  Flat hierarchy tailored to the editor (no Moving/Static split because no
  object moves in the editor). GameObject has a virtual destructor and a pure
  virtual draw() overridden by every derived class. No GameObject class inherits
  from or stores any SFML drawable; temporary sf::Sprite instances are created
  only inside GameObject::drawTexture().

- Button (abstract base)
    |-- ObjectButton (7 instances: Player, Monster, Diamond, Wall, Stone, Gift, Empty)
    |-- EraseButton
    |-- ClearButton ("Blank Page")
    |-- SaveButton
  Button has a virtual destructor and pure virtual onClick(), isSelected(), and
  draw() methods overridden by each derived button. Each button reacts to its
  own click by updating EditorState (mode, selectedObject, requestSave, or
  requestClear).

Interaction flow:
  1. Left-click on Toolbar -> Toolbar calls the hit Button's onClick(state).
  2. Left-click on canvas  -> Board::handleClick(pos, state, resources) places
                              or erases persistently using the active tool.
  3. Mouse movement        -> Toolbar and Board update hover state; window
                              redraws after the event.
  4. Pending flags         -> Controller executes requestSave (writes Board.txt)
                              or requestClear (closes window, prompts for new
                              rows/cols, resets board, reopens resized window),
                              then resets each flag.


8. Known Bugs
-------------
none known


9. Other Notes (Design Decisions)
---------------------------------
- Board.txt format:
  Single level only, stored in the executable/working directory under the fixed
  name "Board.txt" (not inside resources/).
  Line 1: "<rows> <cols>" (two integers separated by a single space, each 1..100).
  Lines 2..(rows+1): one line per row containing exact symbols:
    '/' = Player
    '!' = Monster
    'D' = Diamond
    '#' = Wall
    '@' = Stone
    '+' = Gift
    ' ' = Empty cell
  When loading, CRLF ('\r') endings are stripped and lines shorter than cols are
  padded with spaces (in case trailing spaces were trimmed by a text editor).
  Lines longer than cols, invalid characters, multiple players, or invalid
  dimensions are rejected with an error message and fall back to prompting for
  new board dimensions.
- Unique player rule:
  Placing a second Player ('/') moves the player: the previous player cell
  becomes empty (' ') and the new cell becomes the player.
- Occupied cell rule:
  Placing any object on an occupied cell replaces the existing object. If the
  replaced object was the Player, player tracking is updated accordingly.
- Empty tool and Erase button:
  Both are provided as separate toolbar buttons (10 buttons total). Selecting
  Empty sets ToolMode::Place with ObjectType::Empty; selecting Erase sets
  ToolMode::Erase. Both clear the clicked cell to empty (' ').
- Hover preview:
  In Place mode with a visible object, hovering draws a semi-transparent ghost
  sprite and a green highlight border. In Erase mode or with the Empty tool,
  hovering highlights occupied cells in red and empty cells in muted gray.
- Console application:
  add_executable omits WIN32 so the terminal window is available for startup
  prompts and Blank Page dimension prompts.
- Event handling:
  Uses SFML 3.1.0 waitEvent() with event->visit() and overloaded handle()
  methods (no busy pollEvent loop).
