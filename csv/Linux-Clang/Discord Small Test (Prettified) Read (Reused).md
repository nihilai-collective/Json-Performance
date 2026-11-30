
----
### Discord Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Discord%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3192.55 | 0.0376361 | 226.832ms | 6701 | 160 | 90.8099 | 2001.71 | 0.0705148 | 0.764545 | 1(Win) | true |
| Jsonifier (two-stage) | 2669.94 | 0.0921864 | 264.475ms | 6701 | 80 | 389.493 | 2393.53 | 0.0469797 | 0.916839 | 2(Loss) | true |
| Glaze | 2230.95 | 0.218195 | 311.662ms | 6701 | 2560 | 100007 | 2864.51 | 0.0278266 | 1.09907 | 3(Loss) | true |
| simdjson (ondemand) | 1103.96 | 0.14787 | 597.65ms | 6701 | 4890 | 358294 | 5788.76 | 0.199709 | 2.23036 | 4(Loss) | true |
