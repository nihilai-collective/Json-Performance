
----
### Google Maps Response Reverse Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 860.924 | 0.034561 | 2080.24ms | 11812 | 2560 | 52351.7 | 13084.5 | 0.342041 | 5.91276 | 28.0444 | 5.56121 | 0.0143805 | 2.78451e-05 | 4.4314e-06 | 1(Win) | true |
| simdjson (ondemand) | 728.059 | 0.0736067 | 2325.37ms | 11812 | 640 | 83009.7 | 15472.4 | 0.165122 | 7.02414 | 30.3789 | 5.92118 | 0.0131917 | 1.29635e-05 | 6.61404e-07 | 2(Loss) | true |
