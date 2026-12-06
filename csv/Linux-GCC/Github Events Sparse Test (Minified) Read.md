
----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8852.56 | 0.121214 | 1296.9ms | 53331 | 40 | 1939.95 | 5745.27 | 0.0146519 | 0.586133 | 2.78958 | 0.380285 | 0.000620652 | 4.68771e-06 | 2.34385e-06 | 1(Win) | true |
| simdjson (ondemand) | 6821.33 | 0.0388397 | 1471.76ms | 53331 | 1280 | 10734.5 | 7456.09 | 0.0318109 | 0.758431 | 3.38807 | 0.420844 | 0.000952644 | 3.95525e-06 | 5.85963e-07 | 2(Loss) | true |
