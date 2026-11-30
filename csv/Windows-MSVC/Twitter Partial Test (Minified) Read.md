
----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 7109.42 | 0.050551 | 6269.86ms | 466906 | 2560 | 2.5662e+06 | 62631.9 | 0.0506688 | 0.427363 | 1(Win) | true |
| Jsonifier (two-stage) | 7099.22 | 0.0444038 | 6278.27ms | 466906 | 4890 | 3.79303e+06 | 62721.8 | 0.0186107 | 0.427967 | 2(Loss) | true |
| simdjson (ondemand) | 4308.66 | 0.0378086 | 5283.2ms | 466906 | 2560 | 3.90838e+06 | 103345 | 0.0265652 | 0.705246 | 3(Loss) | true |
| Glaze | 2930.1 | 0.131492 | 7807.82ms | 466906 | 2560 | 1.0222e+08 | 151966 | 0.0480447 | 1.03716 | 4(Loss) | true |
