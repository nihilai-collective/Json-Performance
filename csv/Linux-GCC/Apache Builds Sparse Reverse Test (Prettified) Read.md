
----
### Apache Builds Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2396.55 | 0.032562 | 5692.51ms | 124597 | 640 | 166818 | 49581.6 | 0.0908251 | 2.10927 | 9.99011 | 1.86629 | 0.00506532 | 7.09788e-06 | 3.84991e-06 | 1(Win) | true |
| simdjson (ondemand) | 2051.42 | 0.0184649 | 6550.59ms | 124597 | 4890 | 559382 | 57923.3 | 0.0604294 | 2.47064 | 10.1259 | 1.87335 | 0.00788418 | 1.16744e-05 | 7.27253e-06 | 2(Loss) | true |
