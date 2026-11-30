
----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1235.56 | 0.119161 | 1104.73ms | 4926 | 640 | 13137.5 | 3802.16 | 0.10132 | 4.19718 | 17.1585 | 3.23955 | 0.00440647 | 0.000117362 | 6.24873e-05 | 1(Win) | true |
| simdjson (ondemand) | 1012.77 | 0.0774182 | 1184.31ms | 4926 | 1280 | 16506.9 | 4638.58 | 0.241242 | 5.03927 | 19.6439 | 3.42712 | 0.00410148 | 0.000157011 | 8.24706e-05 | 2(Loss) | true |
