
----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 1989.79 | 0.0673354 | 68.3453ms | 1313 | 80 | 14.3646 | 629.3 | 0.139237 | 1.19002 | 1(Win) | true |
| simdjson (reflection) | 1082.15 | 0.0403609 | 116.647ms | 1313 | 160 | 34.8978 | 1157.12 | 0.0318781 | 2.23554 | 2(Loss) | true |
| Glaze | 1019.19 | 0.120218 | 131.056ms | 1313 | 80 | 174.522 | 1228.6 | 0.0427498 | 2.37737 | 3(Loss) | true |
| simdjson (ondemand) | 340.148 | 0.0361397 | 363.418ms | 1313 | 30 | 53.0989 | 3681.27 | 0.0434444 | 7.22564 | 4(Loss) | true |
