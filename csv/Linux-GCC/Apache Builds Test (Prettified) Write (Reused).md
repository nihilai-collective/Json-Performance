
----
### Apache Builds Test (Prettified) Write (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Write%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 36773.6 | 0.0313981 | 356.326ms | 136037 | 80 | 98.1606 | 3527.94 | 0.174272 | 0.0668257 | 1(Win) | true |
| Glaze | 6815.3 | 0.146499 | 1925.59ms | 136076 | 640 | 498015 | 19041.3 | 0.00402102 | 0.362786 | 2(Loss) | true |
| simdjson (reflection) | 637.217 | 0.157182 | 5197.67ms | 136037 | 320 | 3.27713e+07 | 203596 | 0.0766149 | 3.88463 | 3(Loss) | true |
