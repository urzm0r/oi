/*
    program jest rozwiązaniem na 42pkt do zadania "Wykaz dróg":
    https://sio2.mimuw.edu.pl/c/oi33-2/p/wyk/
*/

#include <bits/stdc++.h>
#define ll long long
#define fi(n) for(ll i = 0; i < n; i++)
#define fip(n) for(ll i = 1; i <= n; i++)
#define fx(n,i) for(ll i = 0; i < n; i++)
#define fxp(n,i) for(ll i = 1; i <= n; i++)

using namespace std;

#define vl vector<ll>
#define vvll vector<vector<ll>>

int main()
{
    cin.tie(0);
    ios::sync_with_stdio(0);

    ll n,m;cin>>n>>m;

    vvll grf(n+1, vl());
    vvll rev_grf(n+1, vl());
    fi(m)
    {
        ll a, b;cin>>a>>b;
        grf[a].push_back(b);

        rev_grf[b].push_back(a);
    }


    // algorytm Kosajaru
    stack<ll> curs;
    stack<ll> koss;
    vector<ll> visited(n+1, false);

    vector<set<ll>> group(n+1, set<ll>());

    vector<ll> whatgroup(n+1);

    auto dfs = [&](auto self, ll ster, ll par = -1) -> void
    {
        curs.push(ster);
        visited[ster] = true;
        for (auto neigh : grf[ster])
        {
            if (neigh == par) continue;
            if (visited[neigh]) continue;
            self(self, neigh, ster);

            while(!curs.empty() and curs.top() != ster)
            {
                koss.push(curs.top());
                curs.pop();
            }
        }
        koss.push(curs.top());
        curs.pop();
    };

    fip(n)
    {
        if (visited[i]) continue;
        dfs(dfs,i);
    }

    fip(n) visited[i] = false;

    // drugie przejście
    auto dfs2 = [&](auto self, ll ster, ll mast, ll par = -1) -> void
    {
        group[mast].insert(ster);
        whatgroup[ster] = mast;
        visited[ster] = true;

        for (auto neigh : rev_grf[ster])
        {
            if (neigh == par) continue;
            if (visited[neigh]) continue;
            self(self, neigh, mast, ster);
        }
    };


    ll masti = 0;
    vector<ll> mprzedstawiciel;
    while(!koss.empty())
    {
        ll cur = koss.top();
        
        koss.pop();
        if (visited[cur]) continue;
        mprzedstawiciel.push_back(cur);
        dfs2(dfs2, cur, masti);
        masti++;
    }

    vector<set<ll>> sgrf(masti, set<ll>());
    fi(masti)
    {
        for (auto member : group[i])
        {
            for (auto neigh : grf[member])
            {
                if (group[i].contains(neigh)) continue;
                sgrf[i].insert(whatgroup[neigh]);
            }
        }
    }

    // posortuj topologicznie
    vector<ll> edgecnt(masti, 0);
    struct topoe
    {
        ll topoi, mi;
    };
    vector<topoe> topo(masti);

    fi(masti)
    {
        for (auto e : sgrf[i])
        {
            edgecnt[e]++;
        }
    }

    queue<ll> delq;
    fi(masti) if(edgecnt[i]==0) delq.push(i);

    ll topoi = 0;
    while(!delq.empty())
    {
        ll cur = delq.front();
        delq.pop();

        topo[cur] = {topoi, cur};
        topoi++;

        for (auto e : sgrf[cur])
        {
            edgecnt[e]--;
            if (edgecnt[e] == 0) delq.push(e);
        }
    }

    // sprawdź osiągalność
    vector<vector<bool>> reach(masti, vector<bool>(masti, false));
    auto reachdfs = [&](auto self, ll ster, ll rmast, ll par = -1) -> void
    {
        reach[rmast][ster] = true;
        
        for (auto neigh : sgrf[ster])
        {
            if (neigh == par) continue;
            self(self, neigh, rmast, ster);
        }
    };

    fi(masti)
    {
        reachdfs(reachdfs, i, i);
    }

    // pierwsze krawędzie t1-e>tn
    ll ans = 0;
    struct edge{ ll a,b; };
    queue<edge> ansq;

    auto topocmp = [](topoe& a, topoe& b)
    {
        return a.topoi < b.topoi;
    };
    sort(topo.begin(), topo.end(), topocmp);

    fi(masti)
    {
        for (ll j = masti-1; j > i; j--)
        {
            if (reach[topo[i].mi][topo[j].mi]) continue;
            ans++;
            ansq.push({mprzedstawiciel[topo[i].mi], mprzedstawiciel[topo[j].mi]});
        }
    }

    // drugie krawedzie: ti->(ti-1)
    for (ll i = masti-1; i >= 1; i--)
    {
        ans++;
        ansq.push({mprzedstawiciel[topo[i].mi], mprzedstawiciel[topo[i-1].mi]});
    }

    cout << ans << "\n";
    while(!ansq.empty())
    {
        auto cur = ansq.front();
        ansq.pop();
        cout << cur.a << " " << cur.b << "\n";
    }
    
}