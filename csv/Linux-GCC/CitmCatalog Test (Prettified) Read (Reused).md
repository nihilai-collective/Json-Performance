
----
### CitmCatalog Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3376.03 | 0.0709009 | 9397.38ms | 1151920 | 320 | 1.70328e+07 | 325399 | 0.386776 | 1.49964 | 7.24052 | 1.20928 | 0.00490745 | 0.0282637 | 1.5268e-05 | 1(Win) | true |
| simdjson (ondemand) | 2725.82 | 0.0453316 | 5638.6ms | 1151920 | 320 | 1.06808e+07 | 403018 | 0.0301419 | 1.85661 | 7.98977 | 1.25278 | 0.00764968 | 0.0318169 | 5.84079e-06 | 2(Loss) | true |
