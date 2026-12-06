
----
### Github Events Small Test (Minified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Small%20Test%20%28Minified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 13665.9 | 0.192537 | 16.5154ms | 1996 | 320 | 23.0156 | 139.291 | 0.317339 | 0.146635 | 1(Win) | true |
| simdjson (reflection) | 9636.89 | 0.102934 | 22.5325ms | 1996 | 1280 | 52.9141 | 197.526 | 0.226119 | 0.222034 | 2(Loss) | true |
| Glaze | 5975.74 | 0.137963 | 34.7307ms | 1996 | 320 | 61.8037 | 318.544 | 0.189958 | 0.379085 | 3(Loss) | true |
