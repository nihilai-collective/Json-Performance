
----
### Bool Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Bool%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2630.26 | 0.242193 | 36.4806ms | 905 | 30 | 18.9471 | 328.133 | 0.193384 | 0.86081 | 1(Win) | true |
| Glaze | 2194.06 | 0.0641312 | 43.8863ms | 905 | 320 | 20.3652 | 393.369 | 0.345172 | 1.05103 | 2(Loss) | true |
| simdjson (reflection) | 1200.26 | 0.0873015 | 76.7192ms | 905 | 40 | 15.7635 | 719.075 | 0.0405449 | 1.98431 | 3(Loss) | true |
| simdjson (ondemand) | 477.996 | 0.0396235 | 193.116ms | 905 | 80 | 40.9492 | 1805.61 | 0.115478 | 5.10579 | 4(Loss) | true |
