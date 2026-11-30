
----
### Google Maps Response Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Google%20Maps%20Response%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 2812.31 | 0.108125 | 1129.92ms | 11812 | 80 | 1500.61 | 4005.54 | 0.0908943 | 1.84227 | 9.12834 | 1.62657 | 0.00210908 | 1.37572e-05 | 0 | 1(Win) | true |
| simdjson (ondemand) | 2182.79 | 0.0464762 | 1241.31ms | 11812 | 1280 | 7363.67 | 5160.73 | 0.0366482 | 2.33372 | 11.0904 | 1.87513 | 0.00316356 | 1.8387e-05 | 4.03456e-06 | 2(Loss) | true |
