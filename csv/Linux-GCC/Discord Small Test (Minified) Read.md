
----
### Discord Small Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Discord%20Small%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Discord%20Small%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2381.8 | 0.111053 | 915.869ms | 4857 | 160 | 746.289 | 1944.75 | 0.029558 | 2.20738 | 8.58534 | 1.61231 | 0.000213609 | 2.95965e-05 | 2.57361e-06 | 1(Win) | true |
| Glaze | 1840.45 | 0.121003 | 974.509ms | 4857 | 2560 | 23742 | 2516.77 | 0.00717014 | 2.82749 | 11.3265 | 2.2376 | 0.000213448 | 9.90034e-05 | 3.75585e-05 | 2(Loss) | true |
| Jsonifier (two-stage) | 1688.71 | 0.121607 | 999.831ms | 4857 | 80 | 890.096 | 2742.93 | 0.0319104 | 3.09597 | 12.1604 | 2.01668 | 0.00102687 | 5.91929e-05 | 2.05888e-05 | 3(Loss) | true |
| simdjson (reflection) | 1578.71 | 0.0784779 | 1015.99ms | 4857 | 1280 | 6786.39 | 2934.05 | 0.0968298 | 3.30459 | 12.8073 | 2.14392 | 0.000936471 | 7.44737e-05 | 3.42611e-05 | 4(Loss) | true |
| simdjson (ondemand) | 1287.24 | 0.117933 | 1084.8ms | 4857 | 80 | 1440.72 | 3598.39 | 0.0350729 | 4.04672 | 14.2162 | 2.67717 | 0.00163681 | 4.11777e-05 | 5.14721e-06 | 5(Loss) | true |
