
----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 3192.73 | 0.888655 | 10017.8ms | 1151920 | 30 | 2.80485e+08 | 344081 | 0.0198364 | 1(Win) | true |
| Jsonifier (two-stage) | 2539.13 | 0.253634 | 6001.61ms | 1151920 | 640 | 7.70675e+08 | 432651 | 0.0656849 | 2(Loss) | true |
| simdjson (reflection) | 2247.54 | 0.236213 | 7190.14ms | 1151920 | 160 | 2.13284e+08 | 488781 | 0.542391 | 3(Loss) | true |
| simdjson (ondemand) | 2050.94 | 0.282337 | 7360.9ms | 1151920 | 640 | 1.4637e+09 | 535635 | 0.345086 | 4(Loss) | true |
| Glaze | 1931.06 | 0.341421 | 7556.36ms | 1151920 | 640 | 2.41444e+09 | 568889 | 0.959815 | 5(Loss) | true |
