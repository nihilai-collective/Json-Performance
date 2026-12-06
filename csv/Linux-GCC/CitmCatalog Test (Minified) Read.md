
----
### CitmCatalog Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1449.01 | 0.0604723 | 8636.29ms | 500299 | 320 | 1.26876e+07 | 329274 | 0.363811 | 3.49732 | 15.9035 | 2.96956 | 0.0147958 | 0.0108163 | 0.000114182 | 1(Win) | true |
| simdjson (ondemand) | 1160.9 | 0.0359058 | 5319.77ms | 500299 | 640 | 1.39374e+07 | 410994 | 0.0996064 | 4.35639 | 17.7559 | 3.07852 | 0.0222025 | 0.0131379 | 4.45515e-05 | 2(Loss) | true |
