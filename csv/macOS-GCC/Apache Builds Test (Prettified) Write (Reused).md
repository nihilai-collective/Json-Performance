
----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 12965.8 | 0.285531 | 1026.3ms | 136037 | 2560 | 2.08958e+06 | 10005.9 | 0.403129 | 1(Win) | true |
| Glaze | 4834.56 | 0.289635 | 2711.6ms | 136076 | 1280 | 7.73682e+06 | 26842.6 | 1.25462 | 2(Loss) | true |
| simdjson (reflection) | 316.444 | 0.845796 | 9757.85ms | 136037 | 160 | 1.92385e+09 | 409978 | 1.94309 | 3(Loss) | true |
