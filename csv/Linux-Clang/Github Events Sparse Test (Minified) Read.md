
----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7992.49 | 0.0393682 | 1361.55ms | 53331 | 2560 | 16066.7 | 6363.52 | 0.0341368 | 0.642791 | 2.92325 | 0.419343 | 0.000731553 | 4.446e-06 | 7.76401e-07 | 1(Win) | true |
| simdjson (ondemand) | 6589.01 | 0.094702 | 1483.42ms | 53331 | 320 | 17099.7 | 7718.97 | 0.0278207 | 0.775855 | 3.34233 | 0.414768 | 0.00122619 | 7.26594e-06 | 3.98455e-06 | 2(Loss) | true |
