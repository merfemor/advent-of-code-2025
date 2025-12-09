const fs = require('node:fs');

/**
 * @typedef {[number, number, number]} Point3d
 */

/**
 * @param {string} filename
 * @return {Point3d[]}
 */
function parseBoxCoorsFromFile(filename) {
    const data = fs.readFileSync(filename, 'utf8')

    const boxCoors = []

    for (const line of data.split("\n")) {
        const lineTrimmed = line.trim()
        if (lineTrimmed.length === 0) {
            continue
        }
        const coorStrs = lineTrimmed.split(",")
        const coor = coorStrs.map(it => parseInt(it))
        boxCoors.push(coor)
    }
    return boxCoors
}

/**
 * @param {Point3d} a
 * @param {Point3d} b
 * @return {number}
 */
function straightLineDistanceBetween(a, b) {
    let sumSquaredDiffs = 0

    for (let i = 0; i < a.length; i++) {
        sumSquaredDiffs += Math.pow(a[i] - b[i], 2)
    }
    return Math.sqrt(sumSquaredDiffs)
}


/**
 * @template T
 * @param {number} size
 * @param {T} initialValue
 * @return {T[][]}
 */
function createMatrix(size, initialValue) {
    return Array.from({length: size}, () =>
        Array.from({length: size}, () => initialValue)
    )
}

/**
 * @param {Point3d[]} coors
 * @param {*} skipPredicate
 * @return {number[]}
 */
function findWithMinDistanceAndPredicate(coors, skipPredicate) {
    let minDistance = Number.MAX_VALUE
    const bestPair = [-1, -1]

    for (let i = 0; i < coors.length; i++) {
        for (let j = i + 1; j < coors.length; j++) {
            if (skipPredicate(i, j) === true) {
                continue
            }
            const d = straightLineDistanceBetween(coors[i], coors[j])
            if (d < minDistance) {
                minDistance = d
                bestPair[0] = i
                bestPair[1] = j
            }
        }
    }

    return bestPair
}

/**
 * @param {number[]} circuits
 * @param {number} i
 * @param {number} j
 */
function connectCircuits(circuits, i, j) {
    const prevCircuit = circuits[i]
    const newCircuit = circuits[j]
    for (let k = 0; k < circuits.length; k++) {
        if (circuits[k] === prevCircuit) {
            circuits[k] = newCircuit
        }
    }
}

/**
 * @param {Point3d[]} coors
 * @param {number} connections
 * @return {number[]}
 */
function connectInCircuits(coors, connections) {
    const circuits = Array.from({length: coors.length}, (_, i) => i);
    const connected = createMatrix(coors.length, false)

    for (let i = 0; i < connections; i++) {
        const [bestI, bestJ] = findWithMinDistanceAndPredicate(coors, (i, j) => connected[i][j])

        connected[bestI][bestJ] = true
        connected[bestJ][bestI] = true

        if (circuits[bestI] === circuits[bestJ]) {
            continue
        }
        connectCircuits(circuits, bestI, bestJ)
    }

    return circuits
}

/**
 * @param {Point3d[]} coors
 * @param {number} connections
 * @return {number}
 */
function solvePart1(coors, connections) {
    const circuits = connectInCircuits(coors, connections)
    const sz = circuits.length
    const cnt = Array.from({length: sz}, () => 0);
    for (const n of circuits) {
        cnt[n]++
    }
    // Bug that costed 1 hour: default sort() compares numbers converted to strings (WAT?)
    cnt.sort((a, b) => a - b)

    return cnt[sz - 1] * cnt[sz - 2] * cnt[sz - 3]
}

/**
 * @param {Point3d[]} coors
 * @return {number}
 */
function solvePart2(coors) {
    const circuits = Array.from({length: coors.length}, (_, i) => i);
    let notConnectedCircuits = coors.length - 1

    let lastConnectedI = -1
    let lastConnectedJ = -1

    while (notConnectedCircuits > 0) {
        const [bestI, bestJ] = findWithMinDistanceAndPredicate(coors, (i, j) => circuits[i] === circuits[j])

        connectCircuits(circuits, bestI, bestJ)

        lastConnectedI = bestI
        lastConnectedJ = bestJ
        notConnectedCircuits--
    }

    if (lastConnectedJ < 0) {
        throw Error(`Failed to connected circuits`)
    }

    return coors[lastConnectedI][0] * coors[lastConnectedJ][0]
}

function main() {
    const coors = parseBoxCoorsFromFile("input.txt")

    const ans1 = solvePart1(coors, 1000)
    console.log("Answer Part 1:", ans1)

    const ans2 = solvePart2(coors)
    console.log("Answer Part 2:", ans2)
}

main()