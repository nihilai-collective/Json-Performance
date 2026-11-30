
----
### Instruments Small Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Instruments%20Small%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3116.29 | 0.13307 | 864.399ms | 4669 | 80 | 289.218 | 1428.85 | 0.0770443 | 1.69912 | 6.81688 | 1.36517 | 0.00111641 | 5.35447e-06 | 0 | 1(Win) | true |
| Glaze | 2294.31 | 0.0627175 | 918.638ms | 4669 | 2560 | 3792.8 | 1940.76 | 0.0402106 | 2.27679 | 8.88263 | 1.65282 | 0.00098405 | 4.34214e-05 | 2.27565e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 2100.58 | 0.105693 | 934.67ms | 4669 | 640 | 3212.5 | 2119.75 | 0.168345 | 2.49034 | 10.0454 | 1.70593 | 0.00154945 | 3.24614e-05 | 6.69308e-06 | 3(Loss) | true |
| simdjson (reflection) | 1756.78 | 0.0611708 | 982.002ms | 4669 | 2560 | 6153.75 | 2534.58 | 0.241934 | 2.97044 | 12.081 | 1.7342 | 0.000783174 | 4.92778e-05 | 2.09159e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1475.38 | 0.0797426 | 1034.61ms | 4669 | 80 | 463.354 | 3018.01 | 0.0368756 | 3.53901 | 13.9574 | 2.37631 | 0.00145106 | 0.000107089 | 4.5513e-05 | 5(Loss) | true |
