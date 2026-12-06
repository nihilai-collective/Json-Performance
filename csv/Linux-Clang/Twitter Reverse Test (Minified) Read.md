
----
### Twitter Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Twitter%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 915.556 | 0.0758112 | 6272.45ms | 466906 | 640 | 8.70035e+07 | 486345 | 0.307822 | 5.59092 | 21.0413 | 4.10905 | 0.0274542 | 0.0028033 | 0.000132963 | 1(Win) | true |
| simdjson (ondemand) | 404.138 | 0.268685 | 7038.69ms | 466906 | 30 | 2.62909e+08 | 1.10179e+06 | 0.178863 | 12.5344 | 51.948 | 9.44958 | 0.0679721 | 0.00387458 | 1.6206e-05 | 2(Loss) | true |
