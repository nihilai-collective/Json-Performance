
----
### Canada Small Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Small%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-Clang/Canada%20Small%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 1742.55 | 0.0612546 | 772.944ms | 11579 | 4890 | 73681.2 | 6337.02 | 0.4476 | 1(Win) | true |
| Jsonifier (two-stage) | 1603.28 | 0.0657337 | 810.885ms | 11579 | 40 | 819.897 | 6887.5 | 0.0203225 | 2(Loss) | true |
| simdjson (ondemand) | 1192 | 0.0658185 | 1087.87ms | 11579 | 30 | 1115.33 | 9263.9 | 0.0464383 | 3(Loss) | true |
| Glaze | 1066.92 | 0.219153 | 1153.75ms | 11579 | 2560 | 1.31709e+06 | 10350 | 0.13045 | 4(Loss) | true |
