import java.io.File;
import java.io.FileInputStream;
import java.util.ArrayList;
import java.util.List;
import java.util.Scanner;
import java.util.function.Predicate;

public class Day2 {
    public static void main(String[] args) throws Exception {
        var ranges = parseFile();
        var ans = 0L;
        for (long[] range : ranges) {
            // To solve part 2 replace Day2::isInvalidIdPart1 with Day2::isInvalidIdPart2
            var r = bruteforceSolution(range[0], range[1], Day2::isInvalidIdPart1);
            ans += r;
        }
        System.out.println("Answer: " + ans);
    }

    private static long bruteforceSolution(long from, long to, Predicate<Long> isInvalidId) {
        var ans = 0L;
        for (long id = from; id <= to; id++) {
            if (isInvalidId.test(id)) {
                ans += id;
            }
        }
        return ans;
    }

    private static boolean isInvalidIdPart1(long id) {
        var s = String.valueOf(id);
        if (s.length() % 2 == 1) {
            return false;
        }
        var firstPart = s.substring(0, s.length() / 2);
        var sndPart = s.substring(s.length() / 2);
        return firstPart.equals(sndPart);
    }

    private static boolean isInvalidIdPart2(long id) {
        var s = String.valueOf(id);
        for (int curLength = 1; curLength <= s.length() / 2; curLength++) {
            if (s.length() % curLength != 0) {
                continue;
            }
            var part = s.substring(0, curLength);
            var target = part.repeat(s.length() / curLength);
            if (s.equals(target)) {
                return true;
            }
        }
        return false;
    }

    private static List<long[]> parseFile() throws Exception {
        var file = new File("input.txt");
        var list = new ArrayList<long[]>();

        try (var stream = new FileInputStream(file)) {
            var sc = new Scanner(stream);
            sc.useDelimiter(",");
            while (sc.hasNext()) {
                var range = sc.next().trim();
                var r = range.split("-");
                var from = Long.parseLong(r[0]);
                var to = Long.parseLong(r[1]);
                list.add(new long[]{from, to});
            }
        }
        return list;
    }
}
