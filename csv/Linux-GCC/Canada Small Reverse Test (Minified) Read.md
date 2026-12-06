
----
### Canada Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 743.423 | 0.0309111 | 1313.98ms | 4630 | 4890 | 16482.6 | 5939.43 | 0.00681277 | 6.9482 | 31.2559 | 6.26523 | 0.00408631 | 4.55816e-05 | 1.26763e-05 | 1(Win) | true |
| simdjson (ondemand) | 698.895 | 0.0579453 | 1355.58ms | 4630 | 640 | 8577.37 | 6317.85 | 0.00492181 | 7.40687 | 36.2423 | 6.75594 | 0.00344695 | 8.33558e-05 | 2.76728e-05 | 2(Loss) | true |
