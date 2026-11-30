
----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2474.24 | 0.691439 | 1151.52ms | 25388 | 40 | 183123 | 9785.6 | 0.065445 | 1(Win) | true |
| Jsonifier | 2384.48 | 0.511512 | 1106.64ms | 25388 | 4890 | 1.31914e+07 | 10153.9 | 0.811432 | 2(Loss) | true |
| simdjson (reflection) | 1854.71 | 0.384657 | 1349.55ms | 25388 | 2560 | 6.45497e+06 | 13054.3 | 1.99947 | 3(Loss) | true |
| Glaze | 1776.52 | 0.486806 | 1539.09ms | 25388 | 80 | 352142 | 13628.8 | 0.306171 | 4(Loss) | true |
| simdjson (ondemand) | 1258.68 | 0.586753 | 1916.14ms | 25388 | 640 | 8.15306e+06 | 19236 | 1.00395 | 5(Loss) | true |
