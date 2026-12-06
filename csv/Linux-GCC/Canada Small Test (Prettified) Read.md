
----
### Canada Small Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Small%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1915.93 | 0.145625 | 573.898ms | 11579 | 4890 | 344483 | 5763.58 | 0.0016325 | 1.28618 | 1(Win) | true |
| Jsonifier (two-stage) | 1893.61 | 0.0442766 | 587.687ms | 11579 | 40 | 266.667 | 5831.5 | 0.0520434 | 1.3014 | 2(Loss) | true |
| simdjson (reflection) | 1668.64 | 0.0884378 | 671.309ms | 11579 | 40 | 1370.1 | 6617.73 | 0.0820441 | 1.47772 | 3(Loss) | true |
| simdjson (ondemand) | 1631.39 | 0.17448 | 687.141ms | 11579 | 1280 | 178535 | 6768.82 | 0.175768 | 1.51153 | 4(Loss) | true |
| Glaze | 1462.62 | 0.0512781 | 790.444ms | 11579 | 40 | 599.515 | 7549.85 | 0.174753 | 1.68671 | 5(Loss) | true |
