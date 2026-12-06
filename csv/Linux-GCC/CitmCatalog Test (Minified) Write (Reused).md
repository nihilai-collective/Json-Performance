
----
### CitmCatalog Test (Minified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 11227.3 | 0.132819 | 4310.71ms | 500299 | 640 | 2.03899e+06 | 42496.8 | 0.0753276 | 0.220358 | 1(Win) | true |
| simdjson (reflection) | 9933.51 | 0.341837 | 4906.82ms | 500299 | 80 | 2.15666e+06 | 48031.6 | 0.0292341 | 0.249083 | 2(Loss) | true |
| Glaze | 4458.86 | 0.237957 | 5531.59ms | 500299 | 80 | 5.18677e+06 | 107005 | 0.465887 | 0.555084 | 3(Loss) | true |
