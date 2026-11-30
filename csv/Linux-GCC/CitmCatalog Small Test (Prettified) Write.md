
----
### CitmCatalog Small Test (Prettified) Write Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/CitmCatalog%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png" target="_blank"><img src="./graphs/Linux-GCC/CitmCatalog%20Small%20Test%20%28Prettified%29%20Write_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 15016.8 | 0.0420404 | 762.449ms | 6938 | 4890 | 167.786 | 440.612 | 0.0903101 | 0.371708 | 1.10205 | 0.143557 | 0.000144281 | 2.98584e-05 | 1.05226e-05 | 1(Win) | true |
| Glaze | 3188.1 | 0.340071 | 933.394ms | 6960 | 1280 | 64165.9 | 2081.99 | 0.395139 | 1.63255 | 4.27629 | 0.70388 | 0.000290612 | 3.72665e-05 | 8.0819e-06 | 2(Loss) | true |
| simdjson (reflection) | 490.628 | 0.0762927 | 2072.64ms | 6938 | 4890 | 517654 | 13486 | 0.250116 | 10.3773 | 38.6432 | 7.27825 | 0.00825194 | 0.000175908 | 8.37096e-05 | 3(Loss) | true |
