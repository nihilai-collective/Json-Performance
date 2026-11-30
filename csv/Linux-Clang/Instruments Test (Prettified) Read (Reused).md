
----
### Instruments Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Instruments%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Instruments%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 3905.67 | 0.127596 | 4704.06ms | 183677 | 1280 | 4.19184e+06 | 44849.7 | 0.163717 | 0.633507 | 1(Win) | true |
| Jsonifier (two-stage) | 3743.02 | 0.140798 | 4858.79ms | 183677 | 2560 | 1.11147e+07 | 46798.6 | 0.157466 | 0.661039 | 2(Loss) | true |
| Glaze | 2206.14 | 0.0752422 | 8161.53ms | 183677 | 1280 | 4.56853e+06 | 79400.2 | 0.404374 | 1.12184 | 3(Loss) | true |
| simdjson (ondemand) | 1023.82 | 0.172565 | 8933.04ms | 183677 | 80 | 6.97358e+06 | 171092 | 0.168412 | 2.41777 | 4(Loss) | true |
