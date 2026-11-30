
----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3339.65 | 0.0590468 | 9498.38ms | 1151920 | 1280 | 4.82887e+07 | 328944 | 0.108176 | 1.50988 | 7.26197 | 1.21019 | 0.0055081 | 0.0323362 | 1.90111e-05 | 1(Win) | true |
| simdjson (ondemand) | 2704.68 | 0.0634732 | 5700.33ms | 1151920 | 640 | 4.25378e+07 | 406169 | 0.0310212 | 1.86251 | 7.95859 | 1.24221 | 0.00799663 | 0.0339503 | 1.36728e-05 | 2(Loss) | true |
