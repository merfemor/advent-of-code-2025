import scala.collection.mutable.ListBuffer
import scala.io.Source

@main
def main(): Unit = {
  val mutableValidIdRanges = ListBuffer[(Long, Long)]()
  val mutableIds = ListBuffer[Long]()
  val source = Source.fromFile("input.txt")
  try {
    for (line <- source.getLines().toList) {
      if (line.contains("-")) {
        val Array(fromStr, toStr) = line.trim.split("-")
        val from = fromStr.toLong
        val to = toStr.toLong
        mutableValidIdRanges.append((from, to))
      } else if (!line.isBlank) {
        mutableIds.append(line.trim.toLong)
      }
    }
  } finally {
    source.close()
  }
  val validIdRanges = mutableValidIdRanges.toList
  val ids = mutableIds.toList

  val answer1 = countFreshIdsPart1(ids, validIdRanges)
  println(s"Answer Part 1: $answer1")

  val answer2 = countFreshIdsPart2(validIdRanges)
  println(s"Answer Part 2: $answer2")
}

def countFreshIdsPart1(ids: List[Long], ranges: List[(Long, Long)]): Long = {
  ids.count(idIsFresh(_, ranges))
}

def countFreshIdsPart2(ranges: List[(Long, Long)]): Long = {
  val sortedRanges = ranges.sorted
  var freshIds = 0L
  var prevRangeEnd = Long.MinValue
  for ((from, to) <- sortedRanges) {
    val start = math.max(prevRangeEnd + 1, from)
    if (start <= to) {
      freshIds += to - start + 1
      prevRangeEnd = to
    }
  }
  freshIds
}

def idIsFresh(id: Long, ranges: List[(Long, Long)]): Boolean =
  ranges.exists((from, to) => from <= id && id <= to)

