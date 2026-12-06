
----
### Discord Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 1971.4 | 0.024458 | 3452.18ms | 56369 | 4890 | 217512 | 27268.8 | 0.00479796 | 2.58305 | 13.0799 | 2.48202 | 0.00318368 | 1.05135e-05 | 3.62061e-06 | 1(Win) | true |
| simdjson (ondemand) | 1375.78 | 0.0273331 | 4633.88ms | 56369 | 2560 | 292014 | 39074.4 | 0.00715231 | 3.69776 | 16.6584 | 2.99535 | 0.00912612 | 1.36933e-05 | 6.38926e-06 | 2(Loss) | true |
