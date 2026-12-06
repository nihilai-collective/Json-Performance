
----
### Instruments Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 604.12 | 0.227279 | 1461.84ms | 4669 | 30 | 8418.6 | 7370.57 | 0.0203471 | 8.57866 | 37.2397 | 7.29942 | 0.0103377 | 0.000342686 | 0.000271293 | 1(Win) | true |
| simdjson (ondemand) | 238.349 | 0.0204872 | 2592.07ms | 4669 | 4890 | 71630.3 | 18681.4 | 0.275985 | 21.5364 | 94.6254 | 19.2868 | 0.0559931 | 6.329e-05 | 1.49794e-05 | 2(Loss) | true |
