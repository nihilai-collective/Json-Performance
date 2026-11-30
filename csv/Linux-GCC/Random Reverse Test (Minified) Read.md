
----
### Random Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 860.087 | 0.0642429 | 5869.89ms | 409725 | 320 | 2.72584e+07 | 454308 | 0.136912 | 5.84657 | 28.0007 | 5.60186 | 0.015435 | 0.0211832 | 3.5237e-05 | 1(Win) | true |
| simdjson (ondemand) | 458.307 | 0.0802793 | 5424.99ms | 409725 | 40 | 1.87387e+07 | 852582 | 0.159089 | 11.023 | 46.683 | 9.3803 | 0.0369512 | 0.0405274 | 8.4691e-05 | 2(Loss) | true |
