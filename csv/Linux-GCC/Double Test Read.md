
----
### Double Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Double%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Double%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Double%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1253.75 | 0.517469 | 148.978ms | 1811 | 40 | 2032.56 | 1377.55 | 0.0350988 | 1.93846 | 1(Win) | true |
| Glaze | 1078.31 | 0.0638743 | 173.583ms | 1811 | 40 | 41.866 | 1601.67 | 0.130422 | 2.25929 | 2(Loss) | true |
| simdjson (ondemand) | 382.828 | 0.106127 | 464.197ms | 1811 | 160 | 3667.79 | 4511.44 | 0.0443514 | 6.42853 | 3(Loss) | true |
| simdjson (reflection) | 358.593 | 0.280136 | 494.704ms | 1811 | 30 | 5461.26 | 4816.33 | 0.579853 | 6.86858 | 4(Loss) | true |
