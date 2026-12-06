
----
### Twitter Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Stream%20Reverse%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 765.507 | 0.116571 | 8354.18ms | 4219120 | 30 | 1.12628e+09 | 5.25621e+06 | 0.434329 | 6.69176 | 26.2132 | 4.77951 | 0.023753 | 0.0540545 | 0.0063963 | 1(Win) | true |
| simdjson (ondemand) | 318.869 | 0.0848901 | 9053.18ms | 4219120 | 40 | 4.5898e+09 | 1.26186e+07 | 0.116078 | 15.8652 | 61.903 | 12.5399 | 0.0891483 | 0.0543444 | 0.00703912 | 2(Loss) | true |
