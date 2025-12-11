import * as fs from 'fs';

function parseFile(filename: string): Map<string, Set<string>> {
    const content = fs.readFileSync(filename, 'utf8');
    const map = new Map<string, Set<string>>()
    content.split("\n").forEach(line => {
        if (line.trim() === "") {
            return
        }
        const [from, tos] = line.trim().split(": ")
        const tosArr = tos.trim().split(" ")
        map.set(from, new Set(tosArr))
    });
    return map
}

function numberOfPaths(connections: Map<string, Set<string>>, cur: string, end: string, calculatedResults: Map<string, number> = new Map()): number {
    if (cur === end) {
        return 1
    }
    if (calculatedResults.has(cur)) {
        return calculatedResults.get(cur)!
    }

    const vs = connections.get(cur)
    if (vs === undefined) {
        return 0
    }
    let res = 0
    for (const v of vs) {
        res += numberOfPaths(connections, v, end, calculatedResults)
    }
    calculatedResults.set(cur, res)
    return res
}

function main() {
    const connections = parseFile("../input.txt")

    function paths(start: string, end: string): number {
        return numberOfPaths(connections, start, end, new Map())
    }

    const ans1 = paths("you", "out")
    console.log("Answer Part 1:", ans1)

    // Only two patterns possible:
    // svr -> ... -> fft -> ... -> dac -> ... -> out
    // svr -> ... -> dac -> ... -> fft -> ... -> out
    const ans2 = paths("svr", "fft") * paths("fft", "dac") * paths("dac", "out") +
        paths("svr", "dac") * paths("dac", "fft") * paths("fft", "out")
    console.log("Answer Part 2:", ans2)
}

main()