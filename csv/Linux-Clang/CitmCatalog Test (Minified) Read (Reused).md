
----
### CitmCatalog Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/CitmCatalog%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2607.55 | 0.297503 | 5591.57ms | 500299 | 160 | 4.74131e+07 | 182977 | 0.32832 | 0.949339 | 1(Win) | true |
| Jsonifier (two-stage) | 2163.36 | 0.316631 | 6552.01ms | 500299 | 160 | 7.80241e+07 | 220547 | 0.331028 | 1.1443 | 2(Loss) | true |
| Glaze | 1655.78 | 0.127578 | 8391.32ms | 500299 | 320 | 4.32474e+07 | 288156 | 0.224924 | 1.49511 | 3(Loss) | true |
| simdjson (ondemand) | 1188.78 | 0.127982 | 5572.2ms | 500299 | 320 | 8.44311e+07 | 401354 | 0.326264 | 2.08251 | 4(Loss) | true |
