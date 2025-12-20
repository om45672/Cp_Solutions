import java.io.BufferedReader
import java.io.InputStreamReader
import java.util.StringTokenizer

private val br = BufferedReader(InputStreamReader(System.`in`))
private var st: StringTokenizer? = null

private fun nextLong(): Long {
    while (st == null || !st!!.hasMoreTokens()) {
        st = StringTokenizer(br.readLine())
    }
    return st!!.nextToken().toLong()
}

fun solve() {
    val n = nextLong()
    val k = nextLong()
    var ans = 0L
    while ((k and (1L shl ans.toInt())) == 0L) ans++
    println(n - ans)
}

fun main() {
    val t = nextLong().toInt()
    repeat(t) {
        solve()
    }
}
