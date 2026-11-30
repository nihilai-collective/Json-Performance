
----
### Twitter Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 16169.6 | 0.268907 | 4395.06ms | 716365 | 640 | 8.26142e+06 | 42250.8 | 0.430791 | 1(Win) | true |
| Glaze | 3768.64 | 1.03738 | 7844.34ms | 716365 | 160 | 5.65846e+08 | 181280 | 0.461075 | 2(Loss) | true |
| simdjson (reflection) | 380.988 | 0.33586 | 5814.09ms | 716365 | 80 | 2.90171e+09 | 1.79318e+06 | 0.35245 | 3(Loss) | true |
