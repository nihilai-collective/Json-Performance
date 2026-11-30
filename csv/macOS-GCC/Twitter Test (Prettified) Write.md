
----
### Twitter Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 17189.1 | 0.0903783 | 4372.31ms | 716365 | 1280 | 1.65159e+06 | 39745 | 0.0427544 | 1(Win) | true |
| Glaze | 3667.96 | 0.67656 | 5000.81ms | 716365 | 80 | 1.27035e+08 | 186256 | 0.142396 | 2(Loss) | true |
| simdjson (reflection) | 382.136 | 0.539874 | 5560.33ms | 716365 | 80 | 7.45258e+09 | 1.78779e+06 | 0.0526514 | 3(Loss) | true |
