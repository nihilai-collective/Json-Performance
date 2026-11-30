
----
### Int64 Test Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 2109.62 | 0.1156 | 780.75ms | 1313 | 4890 | 2302.2 | 593.553 | 0.126944 | 2.56542 | 11.904 | 2.12567 | 0.00136452 | 0.000209171 | 7.2735e-05 | 1(Win) | true |
| simdjson (reflection) | 1049.58 | 0.0653415 | 837.967ms | 1313 | 4890 | 2971.58 | 1193.03 | 0.144397 | 4.9849 | 26.246 | 6.38081 | 0.00119008 | 0.000107311 | 1.86899e-05 | 2(Loss) | true |
| Glaze | 964.993 | 0.0534593 | 847.983ms | 1313 | 80 | 38.4962 | 1297.6 | 0.115465 | 5.40042 | 22.9589 | 2.64052 | 0.00152323 | 2.85605e-05 | 0 | 3(Loss) | true |
| simdjson (ondemand) | 405.986 | 0.0298346 | 1031.98ms | 1313 | 4890 | 4140.55 | 3084.28 | 0.0745074 | 12.6497 | 53.7548 | 10.6101 | 0.00224606 | 0.000146249 | 2.75676e-05 | 4(Loss) | true |
