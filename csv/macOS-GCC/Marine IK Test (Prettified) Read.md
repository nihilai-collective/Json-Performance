
----
### Marine IK Test (Prettified) Read Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Prettified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Prettified%29%20Read_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier (two-stage) | 2077.6 | 0.166935 | 5077.82ms | 7351818 | 80 | 2.53891e+09 | 3.37468e+06 | 0.428536 | 1(Win) | true |
| Jsonifier | 1776.82 | 0.942903 | 5748.63ms | 7351818 | 40 | 5.5373e+10 | 3.94595e+06 | 0.0807825 | 2(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 1662.84 | 1.02596 | 6269.49ms | 7351818 | 80 | 1.49708e+11 | 4.21643e+06 | 10.2974 | -(Loss) | false |
| simdjson (ondemand) | 1607.2 | 0.314535 | 6563.62ms | 7351818 | 30 | 5.64822e+09 | 4.3624e+06 | 0.271264 | 4(Loss) | true |
| Glaze | 1414.43 | 0.594165 | 7582.97ms | 7351818 | 30 | 2.60232e+10 | 4.95693e+06 | 3.19484 | 5(Loss) | true |
