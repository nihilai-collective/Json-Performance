
----
### Twitter Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2195.33 | 0.0595632 | 841.091ms | 2889 | 2560 | 1430.51 | 1255.01 | 0.0843405 | 2.41314 | 8.7134 | 1.52544 | 0.000408202 | 5.3814e-05 | 3.6507e-06 | 1(Win) | true |
| simdjson (ondemand) | 2018.92 | 0.168288 | 856.872ms | 2889 | 80 | 421.944 | 1364.67 | 0.00732722 | 2.63579 | 9.36933 | 1.57286 | 0.00078747 | 8.65351e-05 | 7.78816e-05 | 2(Loss) | true |
