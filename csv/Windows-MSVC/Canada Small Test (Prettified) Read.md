
----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1112.97 | 0.406485 | 1021.88ms | 11579 | 640 | 1.04098e+06 | 9921.72 | 0.190192 | 2.2167 | 1(Win) | true |
| Jsonifier | 1090.04 | 0.202655 | 1042.08ms | 11579 | 2560 | 1.07899e+06 | 10130.5 | 0.0269843 | 2.26402 | 2(Loss) | true |
| simdjson (ondemand) | 384.885 | 0.357325 | 2919.67ms | 11579 | 320 | 3.36323e+06 | 28690.6 | 0.257715 | 6.42476 | 3(Loss) | true |
| Glaze | 343.97 | 0.0864211 | 3219.91ms | 11579 | 30 | 23092 | 32103.3 | 0.06226 | 7.19253 | 4(Loss) | true |
