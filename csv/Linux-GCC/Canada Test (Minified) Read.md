
----
### Canada Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 824.047 | 0.126496 | 8092.44ms | 2251027 | 30 | 3.25787e+08 | 2.60513e+06 | 0.583292 | 3.00432 | 1(Win) | true |
| Jsonifier (two-stage) | 747.747 | 0.142905 | 8754.6ms | 2251027 | 30 | 5.0497e+08 | 2.87095e+06 | 0.815129 | 3.31093 | 2(Loss) | true |
| Glaze | 734.029 | 0.157858 | 9048.19ms | 2251027 | 30 | 6.39429e+08 | 2.92461e+06 | 0.507671 | 3.37285 | 3(Loss) | true |
| simdjson (reflection) | 703.341 | 0.162461 | 9595.88ms | 2251027 | 30 | 7.37651e+08 | 3.05221e+06 | 0.711571 | 3.51998 | 4(Loss) | true |
| simdjson (ondemand) | 688.72 | 0.207388 | 9679.24ms | 2251027 | 40 | 1.67149e+09 | 3.11701e+06 | 0.526603 | 3.5947 | 5(Loss) | true |
