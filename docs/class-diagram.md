
'''mermaid

classDiagram
    direction TB

    class CellState {
        <<abstract>>
        +isAlive()* bool
        +isMutable()* bool
        +clone()* unique_ptr~CellState~
    }

    class AliveState {
        +isAlive() bool
        +isMutable() bool
        +clone() unique_ptr~CellState~
    }

    class DeadState {
        +isAlive() bool
        +isMutable() bool
        +clone() unique_ptr~CellState~
    }

    class ObstacleAliveState {
        +isAlive() bool
        +isMutable() bool
        +clone() unique_ptr~CellState~
    }

    class ObstacleDeadState {
        +isAlive() bool
        +isMutable() bool
        +clone() unique_ptr~CellState~
    }

    CellState <|-- AliveState
    CellState <|-- DeadState
    CellState <|-- ObstacleAliveState
    CellState <|-- ObstacleDeadState

    class Cell {
        -int row_
        -int col_
        -unique_ptr~CellState~ state_
        +getRow() int
        +getCol() int
        +isAlive() bool
        +isMutable() bool
        +setState(unique_ptr~CellState~ state) void
    }

    Cell *-- CellState : state_

    class RuleSet {
        <<abstract>>
        +computeNextState(bool currentlyAlive, int aliveNeighbors)* unique_ptr~CellState~
    }

    class ConwayRuleSet {
        +computeNextState(bool currentlyAlive, int aliveNeighbors) unique_ptr~CellState~
    }

    RuleSet <|-- ConwayRuleSet

    class NeighborStrategy {
        <<abstract>>
        +countAliveNeighbors(const Grid& grid, int row, int col)* int
    }

    class BoundedNeighborStrategy {
        +countAliveNeighbors(const Grid& grid, int row, int col) int
    }

    class ToroidalNeighborStrategy {
        +countAliveNeighbors(const Grid& grid, int row, int col) int
    }

    NeighborStrategy <|-- BoundedNeighborStrategy
    NeighborStrategy <|-- ToroidalNeighborStrategy

    class GridUpdateStrategy {
        <<abstract>>
        +updateGrid(Grid& currentGrid, Grid& nextGrid, const RuleSet& rules)* void
    }

    class SequentialGridUpdate {
        +updateGrid(Grid& currentGrid, Grid& nextGrid, const RuleSet& rules) void
    }

    class ParallelGridUpdate {
        -int threadCount_
        +updateGrid(Grid& currentGrid, Grid& nextGrid, const RuleSet& rules) void
    }

    GridUpdateStrategy <|-- SequentialGridUpdate
    GridUpdateStrategy <|-- ParallelGridUpdate

    class Pattern {
        -string name_
        -int width_
        -int height_
        -vector~vector~int~~ matrix_
        +getName() const string&
        +getMatrix() const vector~vector~int~~&
    }

    class PatternLibrary {
        -map~sf::Keyboard::Key, Pattern~ patternsByKey_
        +registerPattern(sf::Keyboard::Key key, Pattern pattern) void
        +getPattern(sf::Keyboard::Key key) const Pattern*
    }

    PatternLibrary *-- "0..*" Pattern : patterns_

    class Grid {
        -int rows_
        -int cols_
        -vector~vector~Cell~~ cells_
        -unique_ptr~NeighborStrategy~ neighborStrategy_
        -unique_ptr~GridUpdateStrategy~ updateStrategy_
        +getRows() int
        +getCols() int
        +getCell(int r, int c) const Cell&
        +setCellState(int r, int c, unique_ptr~CellState~ state) void
        +applyPattern(const Pattern& pattern, int topRow, int leftCol) void
        +computeNextGeneration(const RuleSet& rules) Grid
        +equals(const Grid& other) const bool
    }

    Grid *-- "1..*" Cell : cells_
    Grid o-- NeighborStrategy : neighborStrategy_
    Grid o-- GridUpdateStrategy : updateStrategy_
    Grid ..> Pattern : applies

    class GridIO {
        +loadFromFile(const string& path) Grid
        +saveIteration(const Grid& grid, const string& outputDir, int iteration) void
    }

    class Game {
        -Grid grid_
        -unique_ptr~RuleSet~ rules_
        -int maxIterations_
        -int currentIteration_
        +step() bool
        +isFinished() const bool
        +getGrid() const Grid&
        +getMutableGrid() Grid&
    }

    Game *-- Grid : grid_
    Game o-- RuleSet : rules_

    class ConsoleRunner {
        +run(Game& game, const string& inputFilePath, int iterations) void
    }

    class SfmlGuiRunner {
        -float stepDelaySeconds_
        -PatternLibrary patterns_
        +run(Game& game) void
        -handleEvents(sf::RenderWindow& window, Game& game) void
        -render(sf::RenderWindow& window, const Grid& grid) void
    }

    SfmlGuiRunner *-- PatternLibrary : patterns_
    ConsoleRunner ..> Game : uses
    ConsoleRunner ..> GridIO : uses
    SfmlGuiRunner ..> Game : uses
   classDiagram
    direction TB

    class CellState {
        <<abstract>>
        +isAlive()* bool
        +isMutable()* bool
        +clone()* unique_ptr~CellState~
    }

    class AliveState {
        +isAlive() bool
        +isMutable() bool
        +clone() unique_ptr~CellState~
    }

    class DeadState {
        +isAlive() bool
        +isMutable() bool
        +clone() unique_ptr~CellState~
    }

    class ObstacleAliveState {
        +isAlive() bool
        +isMutable() bool
        +clone() unique_ptr~CellState~
    }

    class ObstacleDeadState {
        +isAlive() bool
        +isMutable() bool
        +clone() unique_ptr~CellState~
    }

    CellState <|-- AliveState
    CellState <|-- DeadState
    CellState <|-- ObstacleAliveState
    CellState <|-- ObstacleDeadState

    class Cell {
        -int row_
        -int col_
        -unique_ptr~CellState~ state_
        +getRow() int
        +getCol() int
        +isAlive() bool
        +isMutable() bool
        +setState(unique_ptr~CellState~ state) void
    }

    Cell *-- CellState : state_

    class RuleSet {
        <<abstract>>
        +computeNextState(bool currentlyAlive, int aliveNeighbors)* unique_ptr~CellState~
    }

    class ConwayRuleSet {
        +computeNextState(bool currentlyAlive, int aliveNeighbors) unique_ptr~CellState~
    }

    RuleSet <|-- ConwayRuleSet

    class NeighborStrategy {
        <<abstract>>
        +countAliveNeighbors(const Grid& grid, int row, int col)* int
    }

    class BoundedNeighborStrategy {
        +countAliveNeighbors(const Grid& grid, int row, int col) int
    }

    class ToroidalNeighborStrategy {
        +countAliveNeighbors(const Grid& grid, int row, int col) int
    }

    NeighborStrategy <|-- BoundedNeighborStrategy
    NeighborStrategy <|-- ToroidalNeighborStrategy

    class GridUpdateStrategy {
        <<abstract>>
        +updateGrid(Grid& currentGrid, Grid& nextGrid, const RuleSet& rules)* void
    }

    class SequentialGridUpdate {
        +updateGrid(Grid& currentGrid, Grid& nextGrid, const RuleSet& rules) void
    }

    class ParallelGridUpdate {
        -int threadCount_
        +updateGrid(Grid& currentGrid, Grid& nextGrid, const RuleSet& rules) void
    }

    GridUpdateStrategy <|-- SequentialGridUpdate
    GridUpdateStrategy <|-- ParallelGridUpdate

    class Pattern {
        -string name_
        -int width_
        -int height_
        -vector~vector~int~~ matrix_
        +getName() const string&
        +getMatrix() const vector~vector~int~~&
    }

    class PatternLibrary {
        -map~sf::Keyboard::Key, Pattern~ patternsByKey_
        +registerPattern(sf::Keyboard::Key key, Pattern pattern) void
        +getPattern(sf::Keyboard::Key key) const Pattern*
    }

    PatternLibrary *-- "0..*" Pattern : patterns_

    class Grid {
        -int rows_
        -int cols_
        -vector~vector~Cell~~ cells_
        -unique_ptr~NeighborStrategy~ neighborStrategy_
        -unique_ptr~GridUpdateStrategy~ updateStrategy_
        +getRows() int
        +getCols() int
        +getCell(int r, int c) const Cell&
        +setCellState(int r, int c, unique_ptr~CellState~ state) void
        +applyPattern(const Pattern& pattern, int topRow, int leftCol) void
        +computeNextGeneration(const RuleSet& rules) Grid
        +equals(const Grid& other) const bool
    }

    Grid *-- "1..*" Cell : cells_
    Grid o-- NeighborStrategy : neighborStrategy_
    Grid o-- GridUpdateStrategy : updateStrategy_
    Grid ..> Pattern : applies

    class GridIO {
        +loadFromFile(const string& path) Grid
        +saveIteration(const Grid& grid, const string& outputDir, int iteration) void
    }

    class Game {
        -Grid grid_
        -unique_ptr~RuleSet~ rules_
        -int maxIterations_
        -int currentIteration_
        +step() bool
        +isFinished() const bool
        +getGrid() const Grid&
        +getMutableGrid() Grid&
    }

    Game *-- Grid : grid_
    Game o-- RuleSet : rules_

    class ConsoleRunner {
        +run(Game& game, const string& inputFilePath, int iterations) void
    }

    class SfmlGuiRunner {
        -float stepDelaySeconds_
        -PatternLibrary patterns_
        +run(Game& game) void
        -handleEvents(sf::RenderWindow& window, Game& game) void
        -render(sf::RenderWindow& window, const Grid& grid) void
    }

    SfmlGuiRunner *-- PatternLibrary : patterns_
    ConsoleRunner ..> Game : uses
    ConsoleRunner ..> GridIO : uses
    SfmlGuiRunner ..> Game : uses
    classDiagram
    direction TB

    class CellState {
        <<abstract>>
        +isAlive()* bool
        +isMutable()* bool
        +clone()* unique_ptr~CellState~
    }

    class AliveState {
        +isAlive() bool
        +isMutable() bool
        +clone() unique_ptr~CellState~
    }

    class DeadState {
        +isAlive() bool
        +isMutable() bool
        +clone() unique_ptr~CellState~
    }

    class ObstacleAliveState {
        +isAlive() bool
        +isMutable() bool
        +clone() unique_ptr~CellState~
    }

    class ObstacleDeadState {
        +isAlive() bool
        +isMutable() bool
        +clone() unique_ptr~CellState~
    }

    CellState <|-- AliveState
    CellState <|-- DeadState
    CellState <|-- ObstacleAliveState
    CellState <|-- ObstacleDeadState

    class Cell {
        -int row_
        -int col_
        -unique_ptr~CellState~ state_
        +getRow() int
        +getCol() int
        +isAlive() bool
        +isMutable() bool
        +setState(unique_ptr~CellState~ state) void
    }

    Cell *-- CellState : state_

    class RuleSet {
        <<abstract>>
        +computeNextState(bool currentlyAlive, int aliveNeighbors)* unique_ptr~CellState~
    }

    class ConwayRuleSet {
        +computeNextState(bool currentlyAlive, int aliveNeighbors) unique_ptr~CellState~
    }

    RuleSet <|-- ConwayRuleSet

    class NeighborStrategy {
        <<abstract>>
        +countAliveNeighbors(const Grid& grid, int row, int col)* int
    }

    class BoundedNeighborStrategy {
        +countAliveNeighbors(const Grid& grid, int row, int col) int
    }

    class ToroidalNeighborStrategy {
        +countAliveNeighbors(const Grid& grid, int row, int col) int
    }

    NeighborStrategy <|-- BoundedNeighborStrategy
    NeighborStrategy <|-- ToroidalNeighborStrategy

    class GridUpdateStrategy {
        <<abstract>>
        +updateGrid(Grid& currentGrid, Grid& nextGrid, const RuleSet& rules)* void
    }

    class SequentialGridUpdate {
        +updateGrid(Grid& currentGrid, Grid& nextGrid, const RuleSet& rules) void
    }

    class ParallelGridUpdate {
        -int threadCount_
        +updateGrid(Grid& currentGrid, Grid& nextGrid, const RuleSet& rules) void
    }

    GridUpdateStrategy <|-- SequentialGridUpdate
    GridUpdateStrategy <|-- ParallelGridUpdate

    class Pattern {
        -string name_
        -int width_
        -int height_
        -vector~vector~int~~ matrix_
        +getName() const string&
        +getMatrix() const vector~vector~int~~&
    }

    class PatternLibrary {
        -map~sf::Keyboard::Key, Pattern~ patternsByKey_
        +registerPattern(sf::Keyboard::Key key, Pattern pattern) void
        +getPattern(sf::Keyboard::Key key) const Pattern*
    }

    PatternLibrary *-- "0..*" Pattern : patterns_

    class Grid {
        -int rows_
        -int cols_
        -vector~vector~Cell~~ cells_
        -unique_ptr~NeighborStrategy~ neighborStrategy_
        -unique_ptr~GridUpdateStrategy~ updateStrategy_
        +getRows() int
        +getCols() int
        +getCell(int r, int c) const Cell&
        +setCellState(int r, int c, unique_ptr~CellState~ state) void
        +applyPattern(const Pattern& pattern, int topRow, int leftCol) void
        +computeNextGeneration(const RuleSet& rules) Grid
        +equals(const Grid& other) const bool
    }

    Grid *-- "1..*" Cell : cells_
    Grid o-- NeighborStrategy : neighborStrategy_
    Grid o-- GridUpdateStrategy : updateStrategy_
    Grid ..> Pattern : applies

    class GridIO {
        +loadFromFile(const string& path) Grid
        +saveIteration(const Grid& grid, const string& outputDir, int iteration) void
    }

    class Game {
        -Grid grid_
        -unique_ptr~RuleSet~ rules_
        -int maxIterations_
        -int currentIteration_
        +step() bool
        +isFinished() const bool
        +getGrid() const Grid&
        +getMutableGrid() Grid&
    }

    Game *-- Grid : grid_
    Game o-- RuleSet : rules_

    class ConsoleRunner {
        +run(Game& game, const string& inputFilePath, int iterations) void
    }

    class SfmlGuiRunner {
        -float stepDelaySeconds_
        -PatternLibrary patterns_
        +run(Game& game) void
        -handleEvents(sf::RenderWindow& window, Game& game) void
        -render(sf::RenderWindow& window, const Grid& grid) void
    }

    SfmlGuiRunner *-- PatternLibrary : patterns_
    ConsoleRunner ..> Game : uses
    ConsoleRunner ..> GridIO : uses
    SfmlGuiRunner ..> Game : uses
    classDiagram
    direction TB

    class CellState {
        <<abstract>>
        +isAlive()* bool
        +isMutable()* bool
        +clone()* unique_ptr~CellState~
    }

    class AliveState {
        +isAlive() bool
        +isMutable() bool
        +clone() unique_ptr~CellState~
    }

    class DeadState {
        +isAlive() bool
        +isMutable() bool
        +clone() unique_ptr~CellState~
    }

    class ObstacleAliveState {
        +isAlive() bool
        +isMutable() bool
        +clone() unique_ptr~CellState~
    }

    class ObstacleDeadState {
        +isAlive() bool
        +isMutable() bool
        +clone() unique_ptr~CellState~
    }

    CellState <|-- AliveState
    CellState <|-- DeadState
    CellState <|-- ObstacleAliveState
    CellState <|-- ObstacleDeadState

    class Cell {
        -int row_
        -int col_
        -unique_ptr~CellState~ state_
        +getRow() int
        +getCol() int
        +isAlive() bool
        +isMutable() bool
        +setState(unique_ptr~CellState~ state) void
    }

    Cell *-- CellState : state_

    class RuleSet {
        <<abstract>>
        +computeNextState(bool currentlyAlive, int aliveNeighbors)* unique_ptr~CellState~
    }

    class ConwayRuleSet {
        +computeNextState(bool currentlyAlive, int aliveNeighbors) unique_ptr~CellState~
    }

    RuleSet <|-- ConwayRuleSet

    class NeighborStrategy {
        <<abstract>>
        +countAliveNeighbors(const Grid& grid, int row, int col)* int
    }

    class BoundedNeighborStrategy {
        +countAliveNeighbors(const Grid& grid, int row, int col) int
    }

    class ToroidalNeighborStrategy {
        +countAliveNeighbors(const Grid& grid, int row, int col) int
    }

    NeighborStrategy <|-- BoundedNeighborStrategy
    NeighborStrategy <|-- ToroidalNeighborStrategy

    class GridUpdateStrategy {
        <<abstract>>
        +updateGrid(Grid& currentGrid, Grid& nextGrid, const RuleSet& rules)* void
    }

    class SequentialGridUpdate {
        +updateGrid(Grid& currentGrid, Grid& nextGrid, const RuleSet& rules) void
    }

    class ParallelGridUpdate {
        -int threadCount_
        +updateGrid(Grid& currentGrid, Grid& nextGrid, const RuleSet& rules) void
    }

    GridUpdateStrategy <|-- SequentialGridUpdate
    GridUpdateStrategy <|-- ParallelGridUpdate

    class Pattern {
        -string name_
        -int width_
        -int height_
        -vector~vector~int~~ matrix_
        +getName() const string&
        +getMatrix() const vector~vector~int~~&
    }

    class PatternLibrary {
        -map~sf::Keyboard::Key, Pattern~ patternsByKey_
        +registerPattern(sf::Keyboard::Key key, Pattern pattern) void
        +getPattern(sf::Keyboard::Key key) const Pattern*
    }

    PatternLibrary *-- "0..*" Pattern : patterns_

    class Grid {
        -int rows_
        -int cols_
        -vector~vector~Cell~~ cells_
        -unique_ptr~NeighborStrategy~ neighborStrategy_
        -unique_ptr~GridUpdateStrategy~ updateStrategy_
        +getRows() int
        +getCols() int
        +getCell(int r, int c) const Cell&
        +setCellState(int r, int c, unique_ptr~CellState~ state) void
        +applyPattern(const Pattern& pattern, int topRow, int leftCol) void
        +computeNextGeneration(const RuleSet& rules) Grid
        +equals(const Grid& other) const bool
    }

    Grid *-- "1..*" Cell : cells_
    Grid o-- NeighborStrategy : neighborStrategy_
    Grid o-- GridUpdateStrategy : updateStrategy_
    Grid ..> Pattern : applies

    class GridIO {
        +loadFromFile(const string& path) Grid
        +saveIteration(const Grid& grid, const string& outputDir, int iteration) void
    }

    class Game {
        -Grid grid_
        -unique_ptr~RuleSet~ rules_
        -int maxIterations_
        -int currentIteration_
        +step() bool
        +isFinished() const bool
        +getGrid() const Grid&
        +getMutableGrid() Grid&
    }

    Game *-- Grid : grid_
    Game o-- RuleSet : rules_

    class ConsoleRunner {
        +run(Game& game, const string& inputFilePath, int iterations) void
    }

    class SfmlGuiRunner {
        -float stepDelaySeconds_
        -PatternLibrary patterns_
        +run(Game& game) void
        -handleEvents(sf::RenderWindow& window, Game& game) void
        -render(sf::RenderWindow& window, const Grid& grid) void
    }

    SfmlGuiRunner *-- PatternLibrary : patterns_
    ConsoleRunner ..> Game : uses
    ConsoleRunner ..> GridIO : uses
    SfmlGuiRunner ..> Game : uses
    '''
