
----
### Discord Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 744.848 | 0.0590167 | 1349.08ms | 4857 | 640 | 8620.45 | 6218.71 | 0.00914662 | 6.95649 | 29.9036 | 5.88512 | 0.00724759 | 6.75571e-05 | 3.05616e-05 | 1(Win) | true |
| simdjson (ondemand) | 220.596 | 0.0725901 | 2811.26ms | 4857 | 40 | 9292.96 | 20997.6 | 0.00285755 | 22.969 | 107.348 | 22.5736 | 0.049475 | 0.00031398 | 0.000288244 | 2(Loss) | true |
