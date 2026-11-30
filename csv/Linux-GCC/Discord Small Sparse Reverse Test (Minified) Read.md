
----
### Discord Small Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 3185.33 | 0.0740919 | 868.514ms | 4857 | 2560 | 2971.74 | 1454.17 | 0.24575 | 1.6483 | 7.17603 | 1.25818 | 0.000627638 | 1.99454e-05 | 7.23826e-07 | 1(Win) | true |
| simdjson (ondemand) | 2217.29 | 0.121783 | 926.158ms | 4857 | 30 | 194.171 | 2089.03 | 0.389408 | 2.32351 | 10.2265 | 1.70249 | 0.00247752 | 1.37259e-05 | 1.37259e-05 | 2(Loss) | true |
