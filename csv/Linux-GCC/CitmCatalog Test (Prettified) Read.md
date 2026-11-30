
----
### CitmCatalog Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2934.3 | 0.064621 | 9791.22ms | 1151920 | 640 | 3.74595e+07 | 374384 | 0.0177193 | 1.71893 | 7.74618 | 1.32752 | 0.00781211 | 0.0351965 | 7.21838e-05 | 1(Win) | true |
| simdjson (ondemand) | 2440.48 | 0.151143 | 5826.88ms | 1151920 | 40 | 1.85152e+07 | 450139 | 0.0344256 | 2.0683 | 8.44493 | 1.36019 | 0.0101955 | 0.0379415 | 3.90218e-05 | 2(Loss) | true |
