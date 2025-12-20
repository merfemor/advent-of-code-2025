<?php

class ParsedData
{
    /**
     * @var int[]
     */
    public array $presents;
    /**
     * @var Task[]
     */
    public array $tasks;

    public function __construct(array $presents, array $tasks)
    {
        $this->presents = $presents;
        $this->tasks = $tasks;
    }

}

class Task
{
    public int $width;
    public int $height;
    /**
     * @var int[]
     */
    public array $requirements;

    public function __construct(int $width, int $height, array $requirements)
    {
        $this->width = $width;
        $this->height = $height;
        $this->requirements = $requirements;
    }
}

function parseFile(string $filename): ParsedData
{
    $handle = fopen($filename, "r");
    $presents = [];
    $readingPresent = false;
    $curPresentOccupied = 0;
    $tasks = [];

    while (($line = fgets($handle)) !== false) {
        $line = trim($line);
        if (strlen($line) == 0) {
            if ($readingPresent) {
                $presents[] = $curPresentOccupied;
                $curPresentOccupied = 0;
                $readingPresent = false;
            }
        } else if ($line[-1] == ":") {
            $readingPresent = true;
        } else if ($readingPresent) {
            $curPresentOccupied += substr_count($line, "#");
        } else {
            assert(str_contains($line, "x"));
            $r1 = explode(":", $line);
            $r2 = explode("x", $r1[0]);
            $width = intval($r2[0]);
            $height = intval($r2[1]);
            $numberStrs = explode(" ", trim($r1[1]));
            $numbers = array_map('intval', $numberStrs);
            assert(count($presents) === count($numbers));
            $tasks[] = new Task($width, $height, $numbers);
        }
    }

    fclose($handle);
    return new ParsedData($presents, $tasks);
}

function main(): void
{
    $parsedData = parseFile("input.txt");
    $cnt_fit = 0;
    foreach ($parsedData->tasks as $task) {
        $totalCells = $task->width * $task->height;
        $totalOccupied = 0;
        for ($i = 0; $i < count($task->requirements); $i++) {
            $requiredPresents = $task->requirements[$i];
            $presentOccupiesCells = $parsedData->presents[$i];
            $totalOccupied += $requiredPresents * $presentOccupiesCells;
        }
        // Naive approach, we expect that all gifts can be placed,
        // (which is even not the case for test data)
        if ($totalOccupied <= $totalCells) {
            $cnt_fit++;
        }
    }
    echo "Answer Part 1: " . $cnt_fit . "\n";
}

main();
