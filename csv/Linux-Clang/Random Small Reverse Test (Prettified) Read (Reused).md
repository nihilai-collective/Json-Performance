
----
### Random Small Reverse Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Reverse%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1348.87 | 0.0283833 | 1353.86ms | 8051 | 4890 | 12764.2 | 5692.2 | 0.00728086 | 3.82963 | 16.1999 | 3.15377 | 0.00494559 | 8.80633e-05 | 4.19107e-05 | 1(Win) | true |
| simdjson (ondemand) | 920.906 | 0.168332 | 1618.2ms | 8051 | 80 | 15757.7 | 8337.48 | 0.0928675 | 5.61911 | 26.9634 | 4.68352 | 0.00572134 | 2.17364e-05 | 0 | 2(Loss) | true |
