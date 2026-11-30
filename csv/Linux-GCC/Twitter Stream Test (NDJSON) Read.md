
----
### Twitter Stream Test (NDJSON) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Stream%20Test%20%28NDJSON%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Stream%20Test%20%28NDJSON%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Stream%20Test%20%28NDJSON%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2035.43 | 0.108652 | 6934.88ms | 4219120 | 80 | 3.69062e+08 | 1.97682e+06 | 0.233756 | 2.47427 | 8.84798 | 1.51019 | 0.0166029 | 0.0532186 | 0.000365423 | 1(Win) | true |
| simdjson (ondemand) | 1907.28 | 0.0720451 | 7376.31ms | 4219120 | 80 | 1.84806e+08 | 2.10964e+06 | 0.16676 | 2.64126 | 9.37936 | 1.53148 | 0.0140783 | 0.0540085 | 0.000573914 | 2(Loss) | true |
