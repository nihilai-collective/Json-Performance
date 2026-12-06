
----
### Canada Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| simdjson (reflection) | 1931.66 | 0.953885 | 6433.99ms | 2090326 | 80 | 7.75264e+09 | 1.03201e+06 | 0.327294 | 1(Win) | true |
| Jsonifier | 1776.12 | 0.286336 | 7037.8ms | 2090326 | 320 | 3.3051e+09 | 1.12238e+06 | 0.0248695 | 2(Loss) | true |
| Glaze | 1737.82 | 0.333295 | 7382.46ms | 2090234 | 160 | 2.33862e+09 | 1.14707e+06 | 0.00460281 | 3(Loss) | true |
