
----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 2650.67 | 0.0535402 | 274.835ms | 6701 | 320 | 533.186 | 2410.93 | 0.032415 | 1(Win) | true |
| Jsonifier (two-stage) | 2480.79 | 0.0436536 | 277.751ms | 6701 | 320 | 404.658 | 2576.02 | 0.00897784 | 2(Loss) | true |
| Glaze | 1856.19 | 0.189507 | 355.023ms | 6701 | 4890 | 208158 | 3442.84 | 0.0106334 | 3(Loss) | true |
| simdjson (ondemand) | 821.039 | 0.87324 | 721.075ms | 6701 | 640 | 2.95665e+06 | 7783.52 | 1.15646 | 4(Loss) | true |
