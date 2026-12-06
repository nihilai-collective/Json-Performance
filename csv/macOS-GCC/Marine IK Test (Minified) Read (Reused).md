
----
### Marine IK Test (Minified) Read (Reused) Results [(Here is the data we used for this test)](https://github.com/nihilai-collective/Jsonifier-Data/blob/c37ef2097d0e19366051fe1a466e4f4dc337359b/corpus-files/Marine%20IK%20Test%20%28Minified%29.json):

<p align="left"><a href="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png" target="_blank"><img src="./graphs/macOS-GCC/Marine%20IK%20Test%20%28Minified%29%20Read%20%28Reused%29_Results.png?raw=true" 
alt="" width="1200"/></a></p>

| Library | Throughput (MB/s) | RSE (%) | Window Duration | File Size (Bytes) | Window Samples (k) | Variance | Latency / Run (ns) | Mean Convergence (%) | Position | Converged |
| ------- | ----------- | ------- | --------- | --------------- | -------------------- | ---------- | ---- | ---------------- | -------- | --------- |
| Jsonifier | 742.58 | 0.417175 | 8775.7ms | 1834197 | 160 | 1.54512e+10 | 2.35561e+06 | 2.14207 | 1(Win) | true |
| Jsonifier (two-stage) | 607.608 | 1.16406 | 5395.28ms | 1834197 | 30 | 3.3691e+10 | 2.87887e+06 | 0.971592 | 2(Loss) | true |
| Glaze | 555.048 | 0.213292 | 5329.07ms | 1834197 | 40 | 1.80734e+09 | 3.15149e+06 | 0.137903 | 3(Loss) | true |
| simdjson (reflection) DID NOT CONVERGE | 542.755 | 0.56817 | 5318.26ms | 1834197 | 80 | 2.68245e+10 | 3.22287e+06 | 10.5238 | -(Loss) | false |
| simdjson (ondemand) | 446.086 | 0.922377 | 6452.44ms | 1834197 | 40 | 5.23278e+10 | 3.92128e+06 | 1.67223 | 5(Loss) | true |
