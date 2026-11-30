
----
### Twitter Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 5166.73 | 0.107785 | 5618.71ms | 264040 | 30 | 82783.7 | 48736.5 | 0.0368513 | 0.978447 | 5.15201 | 0.864063 | 0.00180124 | 2.65111e-06 | 1.38868e-06 | 1(Win) | true |
| simdjson (ondemand) | 3962.6 | 0.014961 | 7106.83ms | 264040 | 2560 | 231389 | 63546.2 | 0.0588269 | 1.27569 | 6.33544 | 0.950943 | 0.0024537 | 4.86728e-06 | 2.62448e-06 | 2(Loss) | true |
