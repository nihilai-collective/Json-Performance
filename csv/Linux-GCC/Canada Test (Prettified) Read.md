
----
### Canada Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Canada%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Linux-GCC/Canada%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Instructions/Byte | Branches/Byte | Branch Misses/Byte | Cache References/Byte | Cache Misses/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | ----------- | ----------- | ----------- | ----------- | ----------- | -------- | --------- |
| Jsonifier | 1917.93 | 0.0607713 | 8293.44ms | 5373214 | 160 | 4.21815e+08 | 2.67179e+06 | 0.0112638 | 2.60094 | 14.0465 | 2.96474 | 0.0057525 | 0.0382791 | 0.000213339 | 1(Win) | true |
| simdjson (reflection) | 1872.34 | 0.0954505 | 8543.8ms | 5373214 | 160 | 1.09188e+09 | 2.73684e+06 | 0.715976 | 2.66739 | 12.9397 | 2.26884 | 0.00473077 | 0.0613191 | 0.00037497 | 2(Loss) | true |
| Jsonifier (two-stage) | 1849.95 | 0.157448 | 8622.78ms | 5373214 | 40 | 7.60826e+08 | 2.76997e+06 | 0.0427685 | 2.69708 | 14.1134 | 2.79798 | 0.00721187 | 0.0626396 | 0.000164538 | 3(Loss) | true |
| simdjson (ondemand) | 1717.51 | 0.151492 | 9323.26ms | 5373214 | 40 | 8.17168e+08 | 2.98356e+06 | 0.324628 | 2.91111 | 13.6435 | 2.49451 | 0.00636105 | 0.0649936 | 0.000383844 | 4(Loss) | true |
| Glaze | 1540.87 | 0.0901168 | 10243ms | 5373214 | 160 | 1.43703e+09 | 3.32558e+06 | 0.864504 | 3.22758 | 15.9033 | 2.91925 | 0.00482525 | 0.0414181 | 0.000218632 | 5(Loss) | true |
