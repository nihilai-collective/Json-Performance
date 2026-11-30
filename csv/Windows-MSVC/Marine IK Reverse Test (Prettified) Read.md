
----
### Marine IK Reverse Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Reverse%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/Windows-MSVC/Marine%20IK%20Reverse%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Cycles/Byte | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | ----------- | -------- | --------- |
| Jsonifier (two-stage) | 2195.53 | 0.134272 | 9958.13ms | 7351818 | 30 | 5.51572e+08 | 3.19342e+06 | 0.0972735 | 1.38426 | 1(Win) | true |
| Jsonifier | 2060.34 | 0.113855 | 5150.4ms | 7351818 | 30 | 4.5034e+08 | 3.40295e+06 | 0.00597556 | 1.47511 | 2(Loss) | true |
| Glaze | 1110.9 | 0.419506 | 9457.01ms | 7351818 | 40 | 2.80398e+10 | 6.31131e+06 | 0.0443583 | 2.73593 | 3(Loss) | true |
| simdjson (ondemand) | 706.829 | 0.270935 | 6970.79ms | 7351818 | 40 | 2.88902e+10 | 9.91928e+06 | 0.015103 | 4.30005 | 4(Loss) | true |
