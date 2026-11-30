
----
### Discord Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1872.2 | 0.0143273 | 3613.81ms | 56369 | 4890 | 82758.7 | 28713.6 | 0.0594774 | 2.70483 | 12.8833 | 2.45856 | 0.00399554 | 1.35247e-05 | 6.88568e-06 | 1(Win) | true |
| simdjson (ondemand) | 1369.85 | 0.0219725 | 4677.49ms | 56369 | 2560 | 190343 | 39243.5 | 0.0517095 | 3.70996 | 16.5966 | 2.97194 | 0.00964216 | 3.23344e-05 | 2.27713e-05 | 2(Loss) | true |
