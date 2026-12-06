
----
### Google Maps Response Small Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Small%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 806.778 | 0.031662 | 1244.48ms | 4390 | 4890 | 13201 | 5189.32 | 0.129918 | 6.41216 | 28.9292 | 5.74738 | 0.010304 | 4.67227e-05 | 1.1506e-05 | 1(Win) | true |
| simdjson (ondemand) | 700.729 | 0.0235462 | 1317.72ms | 4390 | 4890 | 9677.89 | 5974.68 | 0.0484469 | 7.39419 | 31.3825 | 6.11822 | 0.0103487 | 5.65517e-05 | 1.38817e-05 | 2(Loss) | true |
