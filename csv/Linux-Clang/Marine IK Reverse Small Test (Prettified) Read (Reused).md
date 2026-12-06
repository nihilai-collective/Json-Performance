
----
### Marine IK Reverse Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Marine%20IK%20Reverse%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2866.02 | 0.216062 | 695.602ms | 18245 | 1280 | 220241 | 6071.07 | 0.319425 | 0.859879 | 1(Win) | true |
| Jsonifier | 2189.91 | 0.0665069 | 874.025ms | 18245 | 30 | 837.702 | 7945.43 | 0.0293584 | 1.12664 | 2(Loss) | true |
| simdjson (ondemand) | 1967.01 | 0.175604 | 964.585ms | 18245 | 1280 | 308855 | 8845.81 | 0.130726 | 1.25432 | 3(Loss) | true |
| Glaze | 1893.13 | 0.263687 | 1034.49ms | 18245 | 30 | 17620.8 | 9191 | 0.215893 | 1.30405 | 4(Loss) | true |
