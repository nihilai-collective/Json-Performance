
----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1501.8 | 0.112146 | 744.914ms | 11579 | 4890 | 332504 | 7352.91 | 0.115381 | 1(Win) | true |
| Jsonifier (two-stage) | 1426.95 | 0.151489 | 781.45ms | 11579 | 2560 | 351827 | 7738.6 | 0.147531 | 2(Loss) | true |
| simdjson (reflection) | 1338.32 | 0.0991566 | 832.225ms | 11579 | 4890 | 327323 | 8251.11 | 0.24295 | 3(Loss) | true |
| simdjson (ondemand) | 1105.34 | 0.201873 | 1002.53ms | 11579 | 1280 | 520611 | 9990.2 | 0.234779 | 4(Loss) | true |
| Glaze | 1084.61 | 0.109267 | 1027.68ms | 11579 | 2560 | 316820 | 10181.2 | 0.206689 | 5(Loss) | true |
