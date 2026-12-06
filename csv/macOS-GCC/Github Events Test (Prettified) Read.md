
----
### Github Events Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Github%20Events%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Github%20Events%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1748.2 | 0.0624471 | 3717.8ms | 65103 | 4890 | 2.40522e+06 | 35514.9 | 0.445437 | 1(Win) | true |
| Glaze | 1716.93 | 0.122554 | 3700.79ms | 65103 | 640 | 1.25698e+06 | 36161.6 | 0.0354092 | 2(Loss) | true |
| Jsonifier (two-stage) | 1682.49 | 0.0787042 | 4172.51ms | 65103 | 2560 | 2.15939e+06 | 36901.8 | 0.805879 | 3(Loss) | true |
| simdjson (reflection) | 1372.53 | 0.281554 | 4780.02ms | 65103 | 640 | 1.03816e+07 | 45235.6 | 0.847829 | 4(Loss) | true |
| simdjson (ondemand) | 1285.89 | 0.310916 | 5077.72ms | 65103 | 1280 | 2.88465e+07 | 48283.4 | 0.0766897 | 5(Loss) | true |
