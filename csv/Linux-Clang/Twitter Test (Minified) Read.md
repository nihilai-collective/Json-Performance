
----
### Twitter Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 15612.4 | 0.054776 | 3585.64ms | 466906 | 2560 | 624801 | 28520.7 | 0.184823 | 0.325493 | 1.69121 | 0.11295 | 2.12193e-05 | 1.39047e-06 | 9.43712e-07 | 1(Win) | true |
| simdjson (stage-1) | 14041.7 | 0.0614609 | 3891.76ms | 466906 | 640 | 243107 | 31711 | 0.00506009 | 0.366814 | 1.74384 | 0.0739315 | 6.75993e-06 | 5.18707e-07 | 1.07088e-07 | 2(Loss) | true |
