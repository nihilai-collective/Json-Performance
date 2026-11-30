
----
### Random Sparse Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Sparse%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Sparse%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3029.38 | 0.0385283 | 5630.89ms | 676745 | 640 | 4.31204e+06 | 213045 | 0.0376427 | 1.66655 | 8.02352 | 1.46145 | 0.00574968 | 0.000257656 | 1.68777e-05 | 1(Win) | true |
| simdjson (ondemand) | 2271.61 | 0.0578152 | 7423.47ms | 676745 | 80 | 2.15853e+06 | 284114 | 0.107763 | 2.22658 | 9.4266 | 1.62695 | 0.00764069 | 0.00456679 | 1.45365e-05 | 2(Loss) | true |
