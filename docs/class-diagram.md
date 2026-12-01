```mermaid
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
        -unique_ptr~CellState~ state_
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
        +updateGrid(const Grid& current, Grid& next, const RuleSet& rules, const NeighborStrategy& neighbors)* void
    }

    class SequentialGridUpdate {
        +updateGrid(const Grid& current, Grid& next, const RuleSet& rules, const NeighborStrategy& neighbors) void
    }

    class ParallelGridUpdate {
        -int threadCount_
        +updateGrid(const Grid& current, Grid& next, const RuleSet& rules, const NeighborStrategy& neighbors) void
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
        +Grid(int rows, int cols)
        +getRows() int
        +getCols() int
        +getCell(int r, int c) const Cell&
        +setCellState(int r, int c, unique_ptr~CellState~ state) void
        +applyPattern(const Pattern& pattern, int topRow, int leftCol) void
        +equals(const Grid& other) const bool
    }

    Grid *-- "1..*" Cell : cells_
    Grid ..> Pattern : applies

    class GridIO {
        +loadFromFile(const string& path) Grid
        +saveIteration(const Grid& grid, const string& outputDir, int iteration) void
    }

    note for GridIO "Fichier : 0 = morte, 1 = vivante. Bonus : 2 = obstacle mort, 3 = obstacle vivant. En sortie, 0 ou 1 selon isAlive()."

    class Game {
        -Grid current_
        -Grid next_
        -unique_ptr~RuleSet~ rules_
        -unique_ptr~NeighborStrategy~ neighbors_
        -unique_ptr~GridUpdateStrategy~ updater_
        -int maxIterations_
        -int currentIteration_
        +Game(Grid initial, unique_ptr~RuleSet~ rules, unique_ptr~NeighborStrategy~ neighbors, unique_ptr~GridUpdateStrategy~ updater, int maxIterations)
        +step() bool
        +isFinished() const bool
        +getGrid() const Grid&
        +applyPattern(const Pattern& pattern, int row, int col) void
    }

    note for Game "getGrid() renvoie current_. step() calcule next_ à partir de current_, puis échange les deux. Grille stable quand current_.equals(next_)."

    Game *-- "2" Grid : current_, next_
    Game *-- RuleSet : rules_
    Game *-- NeighborStrategy : neighbors_
    Game *-- GridUpdateStrategy : updater_
    Game ..> Pattern : applies

    class Runner {
        <<abstract>>
        +run(Game& game)* void
    }

    Runner <|-- ConsoleRunner
    Runner <|-- SfmlGuiRunner
    Runner ..> Game : uses

    class ConsoleRunner {
        -string outputDir_
        +ConsoleRunner(string outputDir)
        +run(Game& game) void
    }

    note for ConsoleRunner "run() boucle tant que !game.isFinished()"

    class SfmlGuiRunner {
        -float stepDelaySeconds_
        -PatternLibrary patterns_
        +run(Game& game) void
        -handleEvents(sf::RenderWindow& window, Game& game) void
        -render(sf::RenderWindow& window, const Grid& grid) void
    }

    SfmlGuiRunner *-- PatternLibrary : patterns_
    ConsoleRunner ..> GridIO : uses

    class GameTester {
        +runTest(Grid initial, Grid expected, int n) bool
    }

    GameTester ..> Game : uses
    GameTester ..> Grid : uses

```
