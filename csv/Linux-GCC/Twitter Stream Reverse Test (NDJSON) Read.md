
----
### Twitter Stream Reverse Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Stream%20Reverse%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Stream%20Reverse%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 772.903 | 0.12167 | 8295.32ms | 4219120 | 30 | 1.20361e+09 | 5.20592e+06 | 0.480378 | 6.5421 | 26.0782 | 4.75098 | 0.0222568 | 0.0540575 | 0.010208 | 1(Win) | true |
| simdjson (ondemand) | 322.316 | 0.0796128 | 8968.99ms | 4219120 | 30 | 2.96325e+09 | 1.24836e+07 | 0.0311203 | 15.5751 | 61.8839 | 12.52 | 0.0842604 | 0.053942 | 0.00540452 | 2(Loss) | true |
