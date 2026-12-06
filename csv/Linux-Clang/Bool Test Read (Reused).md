
----
### Bool Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Bool%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Bool%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Bool%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1741.28 | 0.0956336 | 54.6088ms | 905 | 160 | 35.9503 | 495.656 | 1.17018 | 1.34404 | 1(Win) | true |
| Glaze | 1346.61 | 0.0985816 | 69.9047ms | 905 | 40 | 15.9686 | 640.925 | 0.212383 | 1.75884 | 2(Loss) | true |
| simdjson (ondemand) | 418.101 | 0.237553 | 220.697ms | 905 | 2560 | 61559.6 | 2064.28 | 0.220233 | 5.84161 | 3(Loss) | true |
