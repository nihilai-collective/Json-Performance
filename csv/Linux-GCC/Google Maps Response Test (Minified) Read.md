
----
### Google Maps Response Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1447.98 | 0.022492 | 1508.61ms | 11812 | 4890 | 14972.3 | 7779.67 | 0.0330701 | 3.53326 | 16.8198 | 3.20153 | 0.00410274 | 3.98368e-05 | 1.87325e-05 | 1(Win) | true |
| simdjson (ondemand) | 1147.69 | 0.0405402 | 1713.82ms | 11812 | 640 | 10133.3 | 9815.22 | 0.205634 | 4.4906 | 19.2031 | 3.60231 | 0.00519863 | 5.48965e-05 | 3.21442e-05 | 2(Loss) | true |
