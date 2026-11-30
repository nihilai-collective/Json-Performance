
----
### Apache Builds Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Apache%20Builds%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1412.14 | 0.217146 | 215.237ms | 2632 | 160 | 2383.65 | 1777.5 | 0.140449 | 1.72557 | 1(Win) | true |
| Glaze | 1300.55 | 0.380207 | 228.69ms | 2632 | 40 | 2153.85 | 1930 | 0 | 1.87171 | 2(Loss) | true |
| Jsonifier (two-stage) | 1274.15 | 0.276856 | 232.906ms | 2632 | 80 | 2379.75 | 1970 | 0 | 1.92122 | 3(Loss) | true |
| simdjson (ondemand) | 1018.28 | 0.165618 | 290.182ms | 2632 | 160 | 2666.67 | 2465 | 0.152362 | 2.40453 | 4(Loss) | true |
