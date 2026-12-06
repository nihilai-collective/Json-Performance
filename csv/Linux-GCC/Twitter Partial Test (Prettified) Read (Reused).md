
----
### Twitter Partial Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Twitter%20Partial%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Twitter%20Partial%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 10272 | 0.117027 | 5979.79ms | 631514 | 640 | 3.01307e+06 | 58631.1 | 0.0388774 | 0.240893 | 1(Win) | true |
| Jsonifier | 10200.5 | 0.13735 | 6025.5ms | 631514 | 640 | 4.20881e+06 | 59042.1 | 0.488845 | 0.242584 | 2(Loss) | true |
| simdjson (ondemand) | 8638.56 | 0.0599115 | 7011.89ms | 631514 | 2560 | 4.46626e+06 | 69717.5 | 0.114251 | 0.286472 | 3(Loss) | true |
| simdjson (reflection) | 8601.25 | 0.105603 | 7076.83ms | 631514 | 1280 | 6.99856e+06 | 70019.9 | 0.180453 | 0.287644 | 4(Loss) | true |
| Glaze | 3710.39 | 0.0403833 | 8290.89ms | 631514 | 2560 | 1.09994e+07 | 162317 | 0.11501 | 0.667137 | 5(Loss) | true |
