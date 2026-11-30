
----
### Google Maps Response Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 830.524 | 0.115517 | 1232.64ms | 4390 | 40 | 1356.36 | 5040.95 | 0.0274495 | 6.25298 | 28.3674 | 5.72164 | 0.0114977 | 4.55581e-05 | 2.84738e-05 | 1(Win) | true |
| simdjson (ondemand) | 717.209 | 0.0243383 | 1304.61ms | 4390 | 2560 | 5167.26 | 5837.4 | 0.0137497 | 7.22237 | 31.2761 | 6.08907 | 0.0110041 | 6.896e-05 | 2.93636e-05 | 2(Loss) | true |
