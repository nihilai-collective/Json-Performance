
----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 4831.83 | 0.273122 | 6621.61ms | 1151920 | 80 | 3.08478e+07 | 227358 | 0.00959297 | 0.512313 | 1(Win) | true |
| Jsonifier | 4715.61 | 0.141839 | 6839.88ms | 1151920 | 320 | 3.49389e+07 | 232962 | 0.190815 | 0.524958 | 2(Loss) | true |
| simdjson (reflection) | 3803.4 | 0.089578 | 8343.68ms | 1151920 | 160 | 1.07108e+07 | 288835 | 0.208552 | 0.650876 | 3(Loss) | true |
| simdjson (ondemand) | 3665.4 | 0.264832 | 8230.34ms | 1151920 | 30 | 1.89001e+07 | 299710 | 0.387032 | 0.675377 | 4(Loss) | true |
| Glaze | 2945.92 | 0.0711259 | 5322.65ms | 1151920 | 320 | 2.25117e+07 | 372908 | 0.0604434 | 0.840334 | 5(Loss) | true |
