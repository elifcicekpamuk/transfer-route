# Transfer Route

Which train should you take when a faster first leg means changing lines?
![Campus to Museum via Park and Center](trip.svg)

Add `--svg` to draw any computed itinerary with service names, transfer penalties and total time. The schematic uses equal stop spacing and is intended for short station names.


```sh
g++ -std=c++17 -O2 main.cpp -o route
./route Campus Center 4 < network.txt
# 9 min | Campus -Green-> Park -Green-> Center
./route Campus Center 0 < network.txt
# 7 min | Campus -Red-> Park -Green-> Center
./route Campus Museum 4 --svg < network.txt > trip.svg
sh test.sh
```

The sample network is fictional. Each row describes a bidirectional link with two station names, a line ID and positive integer minutes. Use single tokens for names. The third argument sets a nonnegative transfer cost. Boarding the first train is free. Exit codes are 0 for success, 1 for disconnected stations and 2 for invalid input.

## Why track the arriving line?

Red reaches Park two minutes earlier. Keeping only the earliest arrival would discard Green, even though changing from Red costs four minutes. Dijkstra's algorithm here keeps a separate distance and predecessor for each (station, line) pair. The first destination state removed from the minimum queue is optimal because all costs are nonnegative.

At a hub with k arriving lines and d outgoing links, the search may examine k × d transitions. The model assumes fixed travel times and ignores departure schedules.
