
----
### Google Maps Response Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Google%20Maps%20Response%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 777.837 | 0.0389064 | 2185.34ms | 11812 | 2560 | 81273.9 | 14482.2 | 0.0022253 | 6.54378 | 29.2893 | 5.94196 | 0.014691 | 3.80969e-05 | 1.90154e-05 | 1(Win) | true |
| simdjson (ondemand) | 711.235 | 0.0228027 | 2318.61ms | 11812 | 4890 | 63782.9 | 15838.4 | 0.0130287 | 7.14281 | 33.0829 | 6.10058 | 0.013179 | 4.88914e-05 | 2.33896e-05 | 2(Loss) | true |
