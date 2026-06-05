# C Algorithms

`Class` 폴더에서 다룬 그래프 알고리즘 흐름 정리입니다.

## Graph

그래프는 정점과 간선의 집합으로 표현합니다.

```text
Graph = <V, E>
```

그래프 알고리즘의 중요한 성질 중 하나는 재귀적 구조입니다. 재귀로 구현한 탐색은 스택 또는 큐를 이용해 비재귀 형태로 바꿀 수 있습니다.

## Overall Flow

```mermaid
flowchart TD
    G["Graph = <V, E>"]

    G --> R["Graph Representation"]
    R --> AM["Adjacency Matrix"]
    R --> AL["Adjacency List"]

    G --> S["Graph Search"]
    S --> DFS["DFS\nstack / recursive"]
    S --> BFS["BFS\nqueue"]
    DFS --> ST["Spanning Tree\nparent-child relation"]
    BFS --> ST

    ST --> BC["Biconnectivity"]
    BC --> AP["Articulation Points\nAP_recur"]
    AP --> EDGE["tree edge / non-tree edge"]

    G --> WG["Weighted Graph"]
    WG --> PRIM["Prim\nheap + node"]
    WG --> KRUSKAL["Kruskal\nheap + edge + union"]
    WG --> DIJKSTRA["Dijkstra\nsimilar idea with Warshall"]

    G --> DG["Directed Graph"]
    DG --> REACH["Reachability\nDFS / Warshall"]
    DG --> FLOYD["All Shortest Paths\nFloyd"]
    DG --> TOPO["Topological Sorting\nAOV / indegree / outdegree"]
    DG --> SCC["Strongly Connected Component\ncycle path / AP_recur + stack"]

    G --> NET["Network"]
    NET --> AOE["AOE\ncritical path / activity"]
    AOE --> EARLY["Earliest"]
    AOE --> LATE["Latest"]
    NET --> FLOW["Flow\nFord-Fulkerson"]
    FLOW --> CAP["capacity / flow / residual"]
    FLOW --> BIP["Bipartite"]
```

## Graph Representation

그래프를 코드로 표현하는 기본 방식입니다.

| Representation | 핵심 |
| --- | --- |
| Adjacency Matrix | 정점 간 연결 여부를 2차원 배열로 표현 |
| Adjacency List | 각 정점에 연결된 정점 목록을 리스트로 표현 |

## Graph Search

그래프 탐색은 DFS와 BFS가 기본입니다.

| Algorithm | 자료구조 | 특징 |
| --- | --- | --- |
| DFS | stack | 재귀 구조와 잘 맞음 |
| BFS | queue | 가까운 정점부터 순서대로 방문 |

탐색의 결과로 `Spanning Tree`를 만들 수 있고, 이를 통해 그래프 안에서의 `parent-child` 관계 같은 위상 정보를 알 수 있습니다.

## Biconnectivity

`Biconnectivity`에서는 단절점(`Articulation Point`)을 찾는 것이 핵심입니다.

- `AP_recur` 같은 재귀 함수를 사용합니다.
- DFS 과정에서 생기는 `tree edge`와 `non-tree edge`를 이용합니다.
- Spanning tree의 부모-자식 관계와 역방향 연결 가능성을 함께 봅니다.

## Weighted Graph

가중치 그래프에서는 최소 비용, 최단 거리 같은 문제를 다룹니다.

| Algorithm | 핵심 자료구조 | 목적 |
| --- | --- | --- |
| Prim | heap + node | MST 구성 |
| Kruskal | heap + edge + union | MST 구성 |
| Dijkstra | priority queue / distance table | 한 정점에서 다른 정점까지의 최단 경로 |

`Dijkstra`는 최단 거리 값을 갱신해 나간다는 점에서 `Warshall` 계열의 거리 갱신 아이디어와 연결해서 볼 수 있습니다.

## Directed Graph

방향 그래프에서 다루는 주요 개념은 다음 4가지입니다.

| Concept | Algorithm / Keyword | 설명 |
| --- | --- | --- |
| Reachability | DFS, Warshall | 한 정점에서 다른 정점으로 도달 가능한지 판단 |
| All Shortest Paths | Floyd | 모든 정점 쌍 사이의 최단 경로 계산 |
| Topological Sorting | AOV, indegree, outdegree | 선후 관계가 있는 작업을 순서대로 정렬 |
| Strongly Connected Component | cycle path, AP_recur, stack | 서로 도달 가능한 정점 집합 찾기 |

모든 정점 쌍의 최단 경로를 구하면 도달 가능성도 함께 판단할 수 있습니다.

## Network

네트워크에서는 작업 흐름과 유량 문제를 다룹니다.

### AOE

`AOE`는 작업(activity)과 임계 경로(`critical path`)를 다룹니다.

- `Earliest`: 가장 빠른 시작 또는 완료 시점
- `Latest`: 가장 늦은 시작 또는 완료 시점
- `Critical Path`: 전체 완료 시간을 결정하는 핵심 경로

### Flow

유량 문제에서는 `Ford-Fulkerson` 알고리즘을 사용합니다.

핵심 개념은 다음과 같습니다.

- `capacity`: 간선이 보낼 수 있는 최대 유량
- `flow`: 현재 흐르고 있는 유량
- `residual`: 추가로 흘려보낼 수 있는 잔여 용량

유량 문제는 `Bipartite` 그래프 문제와도 연결해서 볼 수 있습니다.

## Study Map

```text
Representation
  -> Search
    -> Spanning Tree
      -> Biconnectivity
  -> Weighted Graph
    -> MST
    -> Shortest Path
  -> Directed Graph
    -> Reachability
    -> Floyd
    -> Topological Sorting
    -> SCC
  -> Network
    -> AOE
    -> Flow
```
