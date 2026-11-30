
----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier DID NOT CONVERGE | 1205.91 | 0.749275 | 6554.63ms | 5373214 | 40 | 4.05488e+10 | 4.24931e+06 | 3.73768 | 2.05302 | -(Win) | false |
| Jsonifier (two-stage) | 1167.81 | 1.28276 | 6604.3ms | 5373214 | 30 | 9.50463e+10 | 4.38795e+06 | 1.46573 | 2.12 | 2(Loss) | true |
| simdjson (ondemand) | 426.634 | 0.359272 | 8558.18ms | 5373214 | 40 | 7.4484e+10 | 1.2011e+07 | 0.637914 | 5.80311 | 3(Loss) | true |
| Glaze | 403.814 | 0.25065 | 8900.06ms | 5373214 | 30 | 3.03503e+10 | 1.26897e+07 | 0.867628 | 6.13107 | 4(Loss) | true |
