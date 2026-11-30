
----
### Github Events Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2854.18 | 0.179888 | 65.9808ms | 1691 | 320 | 330.583 | 565.019 | 0.235058 | 0.825503 | 1(Win) | true |
| Jsonifier (two-stage) | 2439.73 | 0.290144 | 80.9572ms | 1691 | 30 | 110.345 | 661 | 0.251509 | 0.974256 | 2(Loss) | true |
| Glaze | 2194.51 | 0.130086 | 83.5658ms | 1691 | 80 | 73.1074 | 734.862 | 0.0357082 | 1.08585 | 3(Loss) | true |
| simdjson (ondemand) | 1642.7 | 0.119524 | 109.298ms | 1691 | 640 | 881.175 | 981.712 | 0.506418 | 1.46241 | 4(Loss) | true |
