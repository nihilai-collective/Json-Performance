
----
### Int64 Test Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Int64%20Test.json):

<p align="left"><a href="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Int64%20Test%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1749.5 | 0.0737489 | 796.072ms | 1313 | 2560 | 713.267 | 715.732 | 0.0629967 | 3.05626 | 13.3679 | 2.45164 | 0.000764292 | 0.00013239 | 3.80807e-05 | 1(Win) | true |
| Glaze | 877.2 | 0.076968 | 867.667ms | 1313 | 2560 | 3090.24 | 1427.47 | 0.0247714 | 5.91358 | 24.3839 | 2.96649 | 0.000772027 | 0.000214502 | 8.65742e-05 | 2(Loss) | true |
| simdjson (reflection) | 874.513 | 0.125465 | 866.491ms | 1313 | 1280 | 4131.01 | 1431.85 | 0.162929 | 5.94545 | 27.5308 | 6.70678 | 0.000835396 | 0.000226699 | 7.19964e-05 | 3(Loss) | true |
| simdjson (ondemand) | 390.496 | 0.054872 | 1047.31ms | 1313 | 1280 | 3962.85 | 3206.62 | 0.145247 | 13.0993 | 55.2551 | 10.936 | 0.000920483 | 0.000136853 | 3.80807e-05 | 4(Loss) | true |
