
----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3242.27 | 0.21038 | 9658.28ms | 1151920 | 1280 | 6.5038e+08 | 338824 | 2.06974 | 1(Win) | true |
| Jsonifier (two-stage) | 2822.48 | 0.697477 | 5336.45ms | 1151920 | 40 | 2.94783e+08 | 389217 | 0.0993063 | 2(Loss) | true |
| Glaze | 2165.87 | 0.190162 | 7743.21ms | 1151920 | 80 | 7.44248e+07 | 507213 | 0.650882 | 3(Loss) | true |
| simdjson (ondemand) | 1555.35 | 1.16229 | 8757.07ms | 1151920 | 40 | 2.69571e+09 | 706307 | 1.7659 | 4(Loss) | true |
