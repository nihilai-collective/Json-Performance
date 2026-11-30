
----
### Github Events Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Github%20Events%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 3027.17 | 0.0314759 | 2883.8ms | 53331 | 4890 | 136757 | 16801.3 | 0.173035 | 1.66329 | 6.24427 | 1.14436 | 0.000753664 | 1.68834e-05 | 9.64766e-06 | 1(Win) | true |
| Jsonifier (two-stage) STATISTICAL TIE | 1925.06 | 0.181654 | 3970.58ms | 53331 | 160 | 368538 | 26420.2 | 0.176265 | 2.61288 | 8.82731 | 1.41776 | 0.0087428 | 8.00426e-05 | 6.39872e-05 | 2(Tie) | true |
| simdjson (reflection) STATISTICAL TIE | 1919.56 | 0.0758843 | 3983.6ms | 53331 | 640 | 258725 | 26495.8 | 0.152994 | 2.63091 | 8.91723 | 1.45145 | 0.00823583 | 5.68384e-05 | 3.45425e-05 | 2(Tie) | true |
| Glaze | 1870.76 | 0.0653359 | 4045.69ms | 53331 | 2560 | 807729 | 27187 | 0.0824967 | 2.67287 | 9.43855 | 1.7803 | 0.0179468 | 5.05393e-05 | 3.34512e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1655.92 | 0.0620511 | 4324.67ms | 53331 | 640 | 232466 | 30714.3 | 0.192049 | 3.04584 | 9.14383 | 1.61413 | 0.00890224 | 7.29231e-05 | 4.46211e-05 | 5(Loss) | true |
