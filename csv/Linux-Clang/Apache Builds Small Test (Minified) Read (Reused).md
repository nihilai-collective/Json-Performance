
----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2342.42 | 0.0691684 | 832.137ms | 2632 | 4890 | 2686.38 | 1071.57 | 0.0846498 | 2.28266 | 9.06915 | 1.57105 | 0.000764696 | 7.88626e-05 | 3.20889e-05 | 1(Win) | true |
| simdjson (ondemand) | 1926.16 | 0.145898 | 854.593ms | 2632 | 40 | 144.592 | 1303.15 | 0.019188 | 2.75742 | 10.4027 | 1.71884 | 0.00208017 | 0.000113982 | 1.8997e-05 | 2(Loss) | true |
