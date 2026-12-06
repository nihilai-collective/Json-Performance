
----
### Twitter Partial Test (Minified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Twitter%20Partial%20Test%20%28Minified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 5377.8 | 0.0922003 | 9687.04ms | 466906 | 30 | 174838 | 82798.9 | 0.0825168 | 1(Win) | true |
| Jsonifier | 5356.93 | 0.0721297 | 8433.45ms | 466906 | 1280 | 4.60115e+06 | 83121.6 | 0.0303078 | 2(Loss) | true |
| simdjson (ondemand) | 4078.86 | 0.416571 | 6735.33ms | 466906 | 30 | 6.20415e+06 | 109167 | 0 | 3(Loss) | true |
| simdjson (reflection) | 3764.34 | 0.65726 | 5854.51ms | 466906 | 160 | 9.67111e+07 | 118288 | 0.481908 | 4(Loss) | true |
| Glaze | 2551.83 | 0.0584085 | 9478.88ms | 466906 | 2560 | 2.65917e+07 | 174493 | 0.0877598 | 5(Loss) | true |
