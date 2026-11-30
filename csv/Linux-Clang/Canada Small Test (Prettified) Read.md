
----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 1830.05 | 0.104721 | 1346.59ms | 11579 | 1280 | 51108.6 | 6034.03 | 0.0533019 | 2.75317 | 12.7431 | 2.44607 | 0.0031586 | 3.2926e-05 | 1.57208e-05 | 1(Win) | true |
| simdjson (ondemand) STATISTICAL TIE | 1782.45 | 0.148519 | 1368.51ms | 11579 | 1280 | 108363 | 6195.16 | 0.049951 | 2.84115 | 13.1841 | 2.20477 | 0.0010313 | 6.47724e-05 | 2.90127e-05 | 2(Tie) | true |
| Jsonifier STATISTICAL TIE | 1781.17 | 0.154184 | 1368.17ms | 11579 | 1280 | 116956 | 6199.62 | 0.0353601 | 2.81406 | 13.0283 | 2.74808 | 0.00407608 | 3.21838e-05 | 1.08629e-05 | 2(Tie) | true |
| Glaze | 1541.91 | 0.156079 | 1469.21ms | 11579 | 640 | 79963.2 | 7161.62 | 0.142571 | 3.28982 | 14.9672 | 2.8974 | 0.00464216 | 2.65837e-05 | 8.63632e-06 | 4(Loss) | true |
