
----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (stage-1) | 2539.97 | 0.0949144 | 52.4865ms | 1313 | 160 | 35.0313 | 492.988 | 0.129481 | 0.922682 | 1(Win) | true |
| simdjson (stage-1) | 1282.97 | 0.0970148 | 100.874ms | 1313 | 30 | 26.8966 | 976 | 0.119393 | 1.87583 | 2(Loss) | true |
