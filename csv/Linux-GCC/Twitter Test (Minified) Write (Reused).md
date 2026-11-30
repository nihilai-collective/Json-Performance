
----
### Twitter Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13271.8 | 0.135994 | 3432.3ms | 475954 | 2560 | 5.53792e+06 | 34200.7 | 0.22008 | 0.186372 | 1(Win) | true |
| simdjson (reflection) | 10204.4 | 0.0702351 | 4429.7ms | 475954 | 4890 | 4.77281e+06 | 44481.4 | 0.273061 | 0.242429 | 2(Loss) | true |
| Glaze | 6596.43 | 0.107882 | 6898.39ms | 475954 | 1280 | 7.05377e+06 | 68810.7 | 0.197315 | 0.375159 | 3(Loss) | true |
