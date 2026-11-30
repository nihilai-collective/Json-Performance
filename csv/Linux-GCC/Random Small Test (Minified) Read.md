
----
### Random Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Random%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Random%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2153.36 | 0.0472829 | 942.244ms | 5094 | 4890 | 5564.16 | 2256.01 | 0.0482607 | 2.43162 | 11.0563 | 2.0055 | 0.00158268 | 3.64517e-05 | 1.46128e-05 | 1(Win) | true |
| Jsonifier (two-stage) | 1470.21 | 0.0916503 | 1053.89ms | 5094 | 640 | 5869.55 | 3304.3 | 0.0615582 | 3.54342 | 15.9751 | 2.62525 | 0.00224498 | 3.06733e-05 | 8.2818e-06 | 2(Loss) | true |
| simdjson (reflection) | 1259.46 | 0.0714024 | 1113.13ms | 5094 | 2560 | 19418.4 | 3857.21 | 0.0129712 | 4.08479 | 15.8854 | 2.58129 | 0.00354507 | 6.06565e-05 | 2.69925e-05 | 3(Loss) | true |
| Glaze | 1237.58 | 0.132678 | 1113.5ms | 5094 | 640 | 17360 | 3925.42 | 0.117683 | 4.19603 | 17.3769 | 3.30899 | 0.00593928 | 5.27581e-05 | 8.89527e-06 | 4(Loss) | true |
| simdjson (ondemand) | 1048.74 | 0.057324 | 1190.17ms | 5094 | 2560 | 18050.7 | 4632.23 | 0.238759 | 4.90417 | 17.3318 | 2.89713 | 0.00468014 | 8.77258e-05 | 4.83872e-05 | 5(Loss) | true |
