
----
### Canada Test (Prettified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier | 2070.17 | 0.0565869 | 8909.61ms | 5373214 | 30 | 5.88583e+07 | 2.4753e+06 | 0.0424075 | 1.19593 | 1(Win) | true |
| Jsonifier (two-stage) | 2010.42 | 0.0299348 | 8998.44ms | 5373214 | 40 | 2.32867e+07 | 2.54887e+06 | 0.000783021 | 1.23147 | 2(Loss) | true |
| simdjson (ondemand) | 1924.03 | 0.0253 | 9704.97ms | 5373214 | 40 | 1.81613e+07 | 2.66332e+06 | 2.12636 | 1.28677 | 3(Loss) | true |
| simdjson (reflection) | 1917.81 | 0.0206854 | 9380.14ms | 5373214 | 80 | 2.44384e+07 | 2.67195e+06 | 0.000286775 | 1.29094 | 4(Loss) | true |
| Glaze | 1826.93 | 0.0409002 | 10072.2ms | 5373214 | 30 | 3.94818e+07 | 2.80487e+06 | 0.0772357 | 1.35516 | 5(Loss) | true |
