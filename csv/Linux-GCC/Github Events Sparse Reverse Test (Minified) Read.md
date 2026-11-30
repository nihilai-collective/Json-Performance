
----
### Github Events Sparse Reverse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Reverse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 6041.24 | 0.0412067 | 1561.6ms | 53331 | 1280 | 15404.7 | 8418.86 | 0.00640344 | 0.841684 | 4.13332 | 0.690293 | 0.00173404 | 7.64682e-06 | 1.23052e-06 | 1(Win) | true |
| simdjson (ondemand) | 4173.87 | 0.0459946 | 1952.6ms | 53331 | 640 | 20103.6 | 12185.4 | 0.00916739 | 1.23566 | 5.84489 | 0.954511 | 0.00227348 | 1.3858e-05 | 8.46717e-06 | 2(Loss) | true |
