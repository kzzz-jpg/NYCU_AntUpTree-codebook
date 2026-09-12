"""Generate a test-only rule adapter; keep the shipped DFS/count/range unchanged."""
from pathlib import Path
import sys
s = Path('dp/digit_dp.hpp').read_text().replace('DigitDP', 'TestDP')
a = s.index('    int go(')
b = s.index('    ull dfs(', a)
s = s[:a] + '''    function<int(int,int)> next_rule;
    function<bool(int,bool)> accept_rule;
    int go(int s,int v) const { return next_rule(s,v); }
    bool ok(int s,bool z) const { return accept_rule(s,z); }
    template<class F,class G>
    ull count(long long x,F go,G ok) {
        next_rule=go; accept_rule=ok;
        return count(x);
    }
    template<class F,class G>
    ull range(long long l,long long r,F go,G ok) {
        next_rule=go; accept_rule=ok;
        return range(l,r);
    }
''' + s[b:]
Path(sys.argv[1]).write_text(s)
