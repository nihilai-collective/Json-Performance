
----
### Marine IK Reverse Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2380.62 | 0.111404 | 730.714ms | 18245 | 4890 | 324205 | 7308.92 | 0.124314 | 1.03578 | 1(Win) | true |
| Jsonifier | 2175.42 | 0.15674 | 792.348ms | 18245 | 4890 | 768543 | 7998.36 | 0.302119 | 1.13386 | 2(Loss) | true |
| simdjson (ondemand) | 1821.93 | 0.1831 | 956.282ms | 18245 | 2560 | 782783 | 9550.17 | 0.126823 | 1.35491 | 3(Loss) | true |
| Glaze | 1652.22 | 0.233259 | 1051.55ms | 18245 | 1280 | 772399 | 10531.2 | 0.127128 | 1.49445 | 4(Loss) | true |
