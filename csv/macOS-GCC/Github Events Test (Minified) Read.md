
----
### Github Events Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1577.95 | 0.254671 | 3485.74ms | 53331 | 160 | 1.07809e+06 | 32232 | 0.0645738 | 1(Win) | true |
| Glaze | 1467.04 | 0.559549 | 3649.14ms | 53331 | 40 | 1.50527e+06 | 34668.8 | 0.488499 | 2(Loss) | true |
| Jsonifier (two-stage) | 1230.8 | 0.917554 | 4070.25ms | 53331 | 160 | 2.30023e+07 | 41323.2 | 1.82088 | 3(Loss) | true |
| simdjson (reflection) | 1203.49 | 0.31215 | 4473.06ms | 53331 | 320 | 5.56869e+06 | 42260.8 | 0.982193 | 4(Loss) | true |
| simdjson (ondemand) | 1054.7 | 0.448648 | 4673.8ms | 53331 | 1280 | 5.99138e+07 | 48222.8 | 0.600816 | 5(Loss) | true |
