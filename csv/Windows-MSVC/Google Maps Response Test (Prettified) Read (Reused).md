
----
### Google Maps Response Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Google%20Maps%20Response%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Google%20Maps%20Response%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2369.4 | 0.205812 | 1146.39ms | 25388 | 2560 | 1.1323e+06 | 10218.6 | 0.358705 | 1.04196 | 1(Win) | true |
| Jsonifier (two-stage) | 2220.13 | 1.00244 | 1209.29ms | 25388 | 160 | 1.91223e+06 | 10905.6 | 1.36517 | 1.11204 | 2(Loss) | true |
| Glaze | 1466.5 | 0.131006 | 1763.65ms | 25388 | 30 | 14034.5 | 16510 | 0.425791 | 1.68599 | 3(Loss) | true |
| simdjson (ondemand) | 1290.71 | 0.231369 | 1984.56ms | 25388 | 1280 | 2.41111e+06 | 18758.5 | 0.257629 | 1.91497 | 4(Loss) | true |
