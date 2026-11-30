
----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2858.98 | 0.0626625 | 5307.95ms | 500299 | 1280 | 1.39979e+07 | 166886 | 0.349835 | 0.865782 | 1(Win) | true |
| Jsonifier (two-stage) | 2371.06 | 0.133121 | 5974.02ms | 500299 | 320 | 2.29626e+07 | 201228 | 0.15689 | 1.04399 | 2(Loss) | true |
| simdjson (ondemand) | 1853.63 | 0.201546 | 7514.48ms | 500299 | 40 | 1.07652e+07 | 257399 | 0.326306 | 1.33546 | 3(Loss) | true |
| Glaze | 1816.06 | 0.0903172 | 7725.48ms | 500299 | 320 | 1.80174e+07 | 262724 | 1.06732 | 1.3631 | 4(Loss) | true |
| simdjson (reflection) | 1800.57 | 0.23666 | 7675ms | 500299 | 30 | 1.17981e+07 | 264985 | 0.195252 | 1.37482 | 5(Loss) | true |
