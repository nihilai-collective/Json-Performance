
----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2199.02 | 0.067427 | 958.662ms | 18245 | 40 | 1138.56 | 7912.52 | 0.207782 | 1(Win) | true |
| Jsonifier | 2092.92 | 0.0716816 | 981.723ms | 18245 | 40 | 1420.55 | 8313.62 | 0.165766 | 2(Loss) | true |
| simdjson (ondemand) STATISTICAL TIE | 1360.08 | 0.0544966 | 1420ms | 18245 | 80 | 3888.55 | 12793.2 | 0.0610303 | 3(Tie) | true |
| Glaze STATISTICAL TIE | 1359.69 | 0.0802128 | 1417.75ms | 18245 | 40 | 4214.61 | 12796.9 | 0.106389 | 3(Tie) | true |
