
----
### Canada Small Sparse Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Sparse%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Sparse%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 7796.78 | 0.149729 | 768.858ms | 4630 | 2560 | 1840.69 | 566.325 | 0.141956 | 0.704674 | 3.52916 | 0.493089 | 0.00043205 | 1.6958e-05 | 4.21841e-06 | 1(Win) | true |
| simdjson (ondemand) | 6413.71 | 0.116815 | 781.03ms | 4630 | 4890 | 3162.66 | 688.449 | 0.0569276 | 0.849872 | 4.11253 | 0.492441 | 0.000432672 | 1.36038e-05 | 2.87094e-06 | 2(Loss) | true |
