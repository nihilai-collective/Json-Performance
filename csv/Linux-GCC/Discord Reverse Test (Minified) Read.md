
----
### Discord Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 699.628 | 0.0610493 | 8396.08ms | 56369 | 1280 | 2.81655e+06 | 76837.5 | 0.13124 | 7.24039 | 34.0185 | 7.06976 | 0.010378 | 9.41896e-05 | 6.61101e-05 | 1(Win) | true |
| simdjson (ondemand) | 196.801 | 0.0394394 | 7162.74ms | 56369 | 1280 | 1.48559e+07 | 273158 | 0.00440613 | 25.6908 | 132.831 | 28.2418 | 0.0304437 | 0.000171554 | 0.000131112 | 2(Loss) | true |
