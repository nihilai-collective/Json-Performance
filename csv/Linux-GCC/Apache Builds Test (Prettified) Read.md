
----
### Apache Builds Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Apache%20Builds%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Apache%20Builds%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2106.07 | 0.0871104 | 5766.7ms | 124597 | 640 | 1.54593e+06 | 56420.2 | 0.0233876 | 1.17503 | 1(Win) | true |
| Jsonifier (two-stage) | 1911.28 | 0.0501001 | 6245.19ms | 124597 | 2560 | 2.48362e+06 | 62170.4 | 0.0148166 | 1.29483 | 2(Loss) | true |
| simdjson (reflection) | 1887.99 | 0.162079 | 6437.33ms | 124597 | 160 | 1.66489e+06 | 62937.1 | 0.0651912 | 1.31076 | 3(Loss) | true |
| Glaze | 1754.48 | 0.0550541 | 6840.28ms | 124597 | 4890 | 6.7984e+06 | 67726.7 | 0.00465546 | 1.41061 | 4(Loss) | true |
| simdjson (ondemand) | 1748.77 | 0.0856114 | 6899.79ms | 124597 | 640 | 2.16568e+06 | 67947.9 | 0.00512138 | 1.41521 | 5(Loss) | true |
