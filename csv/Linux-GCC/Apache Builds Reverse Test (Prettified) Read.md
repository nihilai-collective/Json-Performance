
----
### Apache Builds Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1469.17 | 0.0143952 | 8814.14ms | 124597 | 4890 | 662858 | 80879.2 | 0.158999 | 3.44595 | 16.2156 | 3.2158 | 0.00702803 | 9.60151e-06 | 5.75598e-06 | 1(Win) | true |
| simdjson (ondemand) | 924.71 | 0.216066 | 6942.07ms | 124597 | 30 | 2.3126e+06 | 128500 | 0.0637208 | 5.49956 | 26.0295 | 5.33889 | 0.0100238 | 3.87917e-05 | 3.45113e-05 | 2(Loss) | true |
