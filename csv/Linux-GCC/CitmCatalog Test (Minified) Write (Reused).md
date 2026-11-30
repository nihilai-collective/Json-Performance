
----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 12002.5 | 0.02426 | 4743.98ms | 500299 | 4890 | 454785 | 39752 | 0.3571 | 0.416977 | 1.86282 | 0.222843 | 0.00116266 | 0.00369394 | 5.10206e-06 | 1(Win) | true |
| simdjson (reflection) | 11927.5 | 0.039391 | 4772.48ms | 500299 | 2560 | 635618 | 40002 | 0.0120741 | 0.423117 | 1.90708 | 0.192453 | 0.000970089 | 0.00276652 | 5.16566e-06 | 2(Loss) | true |
| Glaze | 7098.13 | 0.0556374 | 7468.6ms | 500299 | 1280 | 1.79026e+06 | 67218 | 0.0324214 | 0.701556 | 3.75128 | 0.547385 | 0.00133325 | 0.00087022 | 1.22146e-05 | 3(Loss) | true |
