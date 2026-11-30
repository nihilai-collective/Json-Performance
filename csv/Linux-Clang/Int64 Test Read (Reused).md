
----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-Clang/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-Clang/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier (generic) | 687.204 | 0.0659399 | 896.144ms | 1313 | 4890 | 7059.33 | 1822.13 | 0.239083 | 7.60736 | 35.1721 | 6.48896 | 0.0010295 | 0.000101549 | 1.38617e-05 | 1(Win) | true |
| simdjson (ondemand) | 379.269 | 0.0568662 | 1049.14ms | 1313 | 4890 | 17236.6 | 3301.55 | 0.00494615 | 13.5687 | 55.38 | 10.7395 | 0.00175576 | 0.000117435 | 1.91572e-05 | 2(Loss) | true |
