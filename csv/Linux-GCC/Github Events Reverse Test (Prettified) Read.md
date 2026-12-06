
----
### Github Events Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1099.22 | 0.0189742 | 6388.73ms | 65103 | 4890 | 561651 | 56482.7 | 0.0629203 | 4.60878 | 16.706 | 3.28828 | 0.0124595 | 4.33386e-05 | 2.00123e-05 | 1(Win) | true |
| simdjson (ondemand) | 605.867 | 0.0512765 | 5621.67ms | 65103 | 1280 | 3.53423e+06 | 102476 | 0.229817 | 8.39292 | 30.1867 | 6.06784 | 0.0499339 | 7.05133e-05 | 4.31168e-05 | 2(Loss) | true |
