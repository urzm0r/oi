/*
    program jest rozwiązaniem na 100pkt do zadania "Dostawy":
    https://sio2.mimuw.edu.pl/c/oi33-1/p/dos/
*/

#include <iostream>
#include <algorithm>
#include <cmath>
#include <functional>
#include <set>
#include <string>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

long** dist;
bool** forteca;

const long MAXN = 1 << 21;
long* maxV = new long[MAXN];
long* delta = new long[MAXN];

multiset<long, greater<long>> initialDists;
long L;

queue<pair<long,long>> bfsQ;

// zwraca maxV pierwszej na prawo wartości != -1 ( być może siebie ! )
long prev(long l)
{
    return 0;
}

void range(long until, long value)
{
    until--;
    until = (1<<L) + until;
    while (until % 2 == 1)
    {
        // jest prawym
        until /= 2;
    }

    // jest lewym
    delta[until] += value;

    while (until != 1)
    {
        if (until % 2 == 1)
        {
            delta[until-1] += value;
        }
        until /= 2;
    }

}

void add(long l)
{
    if (maxV[(1<<L) + l] == -1)
        {
            maxV[(1<<L) + l] = l;
        }
        else
        {
            maxV[(1<<L) + l]++;
        }
}

void remove(long l)
{
    if (maxV[(1<<L) + l] == l)
    {
        maxV[(1<<L) + l] = -1;
    }
    else
    {
        maxV[(1<<L) + l]--;
    }
}

void subproperty(long parent)
{
    long i = 2*parent;
    long sibling = i+1;

    if (maxV[i] == -1) maxV[parent] = maxV[sibling] + delta[sibling];

    else if (maxV[sibling] == -1) maxV[parent] = maxV[i] + delta[i];

    else maxV[parent] = max(maxV[i] + delta[i], maxV[sibling] + delta[sibling]);
}

void property(long i)
{
    long sibling, parent;
    while (i != 1)
    {
        parent = i/2;
        
        subproperty(parent);

        i = parent;
    }
    
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    long n,q;
    cin>>n>>q;

    dist = new long*[n];
    forteca = new bool*[n];
    for (long i = 0; i < n; i++)
    {
        string line;
        cin>>line;
        
        dist[i] = new long[n];
        forteca[i] = new bool[n];
        for (long j = 0; j < n; j++)
        {
            forteca[i][j] = false;
            switch (line[j])
            {
                case '.':
                    dist[i][j] = -1;
                    break;
                case 'F':
                    dist[i][j] = -1;
                    forteca[i][j] = true;
                    break;
                default:
                    dist[i][j] = 2e6;
            }
        }
    }
    dist[0][0] = 0;

    // BFS
    bfsQ.push(make_pair(0,0));

    pair<long,long> neighs[4] = {{0,1}, {0,-1}, {1,0}, {-1,0}};
    while (!bfsQ.empty())
    {
        pair<long,long> curPos = bfsQ.front();
        bfsQ.pop();
        long curW = curPos.first, curK = curPos.second;
        for (auto neigh : neighs)
        {
            long w = neigh.first;
            long k = neigh.second;

            if (curW + w < 0 || curW + w >= n || curK + k < 0 || curK + k >= n) continue;
            if (dist[curW + w][curK + k] != -1) continue;

            dist[curW + w][curK + k] = dist[curW][curK] + 1;
            bfsQ.push(make_pair(curW + w, curK + k));
        }
    }

    for (long i = 0; i < MAXN; i++)
    {
        delta[i] = 0;
    }
    L = ceilf(log2f(n * n));
    for (long i = (1<<L); i < MAXN; i++)
    {
        maxV[i] = -1;
    }


    for (long i = 0; i < n; i++) for (long j = 0; j < n; j++)
    {
        if (forteca[i][j])
        {
            initialDists.insert(dist[i][j]);
            add(dist[i][j]);
            range(dist[i][j],1);
        }
    }

    for (long i = (1<<L)-1; i >= 1; i--)
    {
        subproperty(i);
    }

    cout << max((long)0,maxV[1]) << "\n";

    // obsłuż zapytania
    for (long i = 0; i < q; i++)
    {
        long w,k;
        cin>>w>>k;
        w--;k--;

        forteca[w][k] xor_eq true;
        if (forteca[w][k])
        {
            // nowa forteca
            initialDists.insert(dist[w][k]);
            add(dist[w][k]);
            range(dist[w][k], 1);
        }
        else
        {
            // zniszczyć
            initialDists.extract(dist[w][k]);
            remove(dist[w][k]);
            range(dist[w][k], -1);
        }
        property((1<<L) + dist[w][k]);

        cout << max((long)0,maxV[1]) << "\n";
    }
    return 0;
}