package day3

import java.io.File

fun main() {
    val banks = File("input.txt").readLines()
    val answerPart1 = banks.sumOf(::findMaxJoltagePart1)
    println("Answer Part 1: $answerPart1")

    val answerPart2 = banks.sumOf(::findMaxJoltagePart2)
    println("Answer Part 2: $answerPart2")
}

private fun findMaxJoltagePart1(bank: String): Int {
    val bankInts = bank.toCharArray().map { it.digitToInt() }
    var biggestNextNumber = bankInts.last()
    var maxJoltage = -1
    for (i in (0 .. bankInts.size - 2).reversed()) {
        val cur = bankInts[i]
        val curMaxJoltage = cur * 10 + biggestNextNumber
        if (curMaxJoltage > maxJoltage) {
            maxJoltage = curMaxJoltage
        }
        if (cur > biggestNextNumber) {
            biggestNextNumber = cur
        }
    }
    return maxJoltage
}

private fun findMaxJoltagePart2(bank: String): Long {
    val biggestNumberOfLength = LongArray(13) { NOT_INITIALIZED }
    biggestNumberOfLength[0] = 0

    val pow10 = generateSequence(1L) { it * 10L }.take(13).toList()

    for (cur in bank.toCharArray().reversed()) {
        val cur = cur.digitToInt().toLong()
        for (l in (0 until biggestNumberOfLength.size - 1).reversed()) {
            val biggestNumberOfCurLength = biggestNumberOfLength[l]
            if (biggestNumberOfCurLength == NOT_INITIALIZED) {
                continue
            }

            val curNumOfNextLength = cur * pow10[l] + biggestNumberOfCurLength
            val bestNumOfNextLength = biggestNumberOfLength[l + 1]
            if (curNumOfNextLength > bestNumOfNextLength) {
                biggestNumberOfLength[l + 1] = curNumOfNextLength
            }
        }
    }
    return biggestNumberOfLength[12]
}

private const val NOT_INITIALIZED = -1L