
----
### Github Events Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 983.954 | 0.0313781 | 5922.54ms | 53331 | 2560 | 673446 | 51689.8 | 0.12986 | 5.17352 | 19.2158 | 3.87808 | 0.0157956 | 4.25336e-05 | 2.00033e-05 | 1(Win) | true |
| simdjson (ondemand) | 442.119 | 0.0585149 | 6268.58ms | 53331 | 2560 | 1.15999e+07 | 115038 | 0.262318 | 11.5349 | 40.73 | 7.346 | 0.067505 | 5.166e-05 | 3.24331e-05 | 2(Loss) | true |
