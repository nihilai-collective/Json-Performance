
----
### Github Events Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 8859.77 | 0.114877 | 1306.69ms | 53331 | 40 | 1739.58 | 5740.6 | 0.00290321 | 0.58551 | 2.73505 | 0.380173 | 0.000692843 | 3.28139e-06 | 4.68771e-07 | 1(Win) | true |
| simdjson (ondemand) | 6900.43 | 0.035765 | 1469.45ms | 53331 | 2560 | 17789.5 | 7370.61 | 0.0561613 | 0.741899 | 3.38614 | 0.419006 | 0.000947876 | 1.56379e-05 | 9.1923e-06 | 2(Loss) | true |
