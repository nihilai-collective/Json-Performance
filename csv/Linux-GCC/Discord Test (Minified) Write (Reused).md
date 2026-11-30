
----
### Discord Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 16890.6 | 0.110853 | 330.257ms | 56369 | 160 | 1991.62 | 3182.71 | 0.137469 | 0.145365 | 1(Win) | true |
| simdjson (reflection) | 13680.5 | 0.0759913 | 398.887ms | 56369 | 40 | 356.667 | 3929.5 | 0.0551689 | 0.179757 | 2(Loss) | true |
| Glaze | 5933.32 | 0.311758 | 935.704ms | 56369 | 320 | 255312 | 9060.3 | 0.0684427 | 0.416058 | 3(Loss) | true |
