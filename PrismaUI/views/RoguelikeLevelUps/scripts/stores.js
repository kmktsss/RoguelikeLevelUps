const CARD_STORE = {
    isTimeoutRunning: false,
    timeoutRef: null,
  
    startTimeout(onHalf, full_time_ms, onComplete) {
      this.cancelTimeout();
  
      const startTime = performance.now();
      const halfTime = full_time_ms / 2;
      const firstHalfTarget = startTime + halfTime;
  
      this.isTimeoutRunning = true;
  
      this.timeoutRef = setTimeout(() => {
        onHalf();
  
        const drift = performance.now() - firstHalfTarget;
        const correctedSecondHalf = Math.max(0, halfTime - drift);
  
        this.timeoutRef = setTimeout(() => {
          this.timeoutRef = null;
          this.isTimeoutRunning = false;
          onComplete && onComplete();
        }, correctedSecondHalf);
  
      }, halfTime);
    },
  
    cancelTimeout() {
      if (this.timeoutRef !== null) {
        clearTimeout(this.timeoutRef);
        this.timeoutRef = null;
      }
      this.isTimeoutRunning = false;
    }
  };
  
 window.RLU.STORES = { CARD_STORE };