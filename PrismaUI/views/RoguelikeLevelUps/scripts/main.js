// struct PerkData {
//   RE::BGSPerk* source = nullptr;
//   std::string name;
//   std::string actorValue;
//   float cost = 0.0f;
//   std::string description;
//   int thisRank = 1;
//   int maxRank = 1;
//   std::vector<PerkData> nextPerks;
// };

const {SVG,UTILS,STORES} = window.RLU;
// data that's loads on init 
const INIT_DATA = {
  sKeyOpenCloseMenu: "U",
  translation:{},
  "avFullNames":{"Alchemy":"Alchemy","Alteration":"Alteration","Archery":"Archery","Block":"Block","Conjuration":"Conjuration","Destruction":"Destruction","Enchanting":"Enchanting","HeavyArmor":"Heavy Armor","Illusion":"Illusion","LightArmor":"Light Armor","Lockpicking":"Lockpicking","OneHanded":"One-handed","Pickpocket":"Pickpocket","Restoration":"Restoration","Smithing":"Smithing","Sneak":"Sneak","Speech":"Speech","TwoHanded":"Two-handed"},
};

// used to ensure some front - back states
const UI_STATE = {
    isSelectBtnLocked:false,
    isAppVisible:false
}

  // ===== COMPONENTS =====
  function NextPerkComponent(perk){
    const formattedName = `${perk.name} ${perk.maxRank > 1 ? UTILS.toRoman(perk.thisRank) : ""}`; 

    return`
      <div class="next-perks-perk">
        <div class="next-perks-name">${formattedName} [${perk.cost}]</div>
        <div class="next-perks-description" >${perk.description}</div>
      </div>
    `
  }
  function PerkCardComponent(perk) {
    const ranksLabel = perk.maxRank === 1 ? `${INIT_DATA.translation.singleRank}` : `${INIT_DATA.translation.ranksLabel}: ${UTILS.toRoman(perk.maxRank)}`;
    const isFinalPerk = perk.nextPerks.length === 0;
    const nextPerksLabel = isFinalPerk ? `${INIT_DATA.translation.finalPerk}` : `${INIT_DATA.translation.nextPerks}: ${perk.nextPerks.length}`;
    const nextLabel = perk.nextPerks.length > 1 ? `${INIT_DATA.translation.nextPerks}: ${perk.nextPerks.length}` : `${INIT_DATA.translation.nextPerk}`;
    const formattedName = `${perk.name} ${perk.maxRank > 1 ? UTILS.toRoman(perk.thisRank) : ""}`; 

    const nextItems = perk.nextPerks.map(NextPerkComponent).join('');

    return `
      <div class="perk-card-container">
        <div class="perk-card-interactive">

            <!-- BACK FACE -->
            <div class="perk-card card-back">
              <h2 class="perk-name">${formattedName}</h2>
              <div class="perk-requirements ${UTILS.getActorValueColor(perk.actorValue)}">${INIT_DATA.avFullNames[perk.actorValue].toUpperCase()} [${perk.cost}]</div>

              <h3>${nextLabel}</h3>
              <div class="scroll-wrapper scroll-wrapper--next-perks">
                <div class="next-perks-container">${nextItems}</div>
              </div>
              <button class="select-btn" data-action="select">${INIT_DATA.translation.selectButton}</button>

            </div>

            <!-- FRONT FACE -->
            <div class="perk-card card-front">
              <h2 class="perk-name">${formattedName}</h2>
              <div class="perk-requirements ${UTILS.getActorValueColor(perk.actorValue)}">${INIT_DATA.avFullNames[perk.actorValue].toUpperCase()} [${perk.cost}]</div>
              <div class="scroll-wrapper">
                  <div class="perk-description">${perk.description}</div>
              </div>
              <div class="perk-extra">
                <span>${ranksLabel}</span>
                <span>${nextPerksLabel}</span>
              </div>

              <button class="select-btn" data-action="select">${INIT_DATA.translation.selectButton}</button>
            </div>
            
          </div>
          ${
            !isFinalPerk 
            ?`<button class="flip-btn" data-action="flip">
              ${SVG.FLIP_ICON}
            </button>`
            :""
          }
          
      </div>
    `;
  }

  // ===== RENDER =====
  function renderPerkGrid(data) {
    const grid = document.getElementById('perkGrid');
    grid.innerHTML = data.map(PerkCardComponent).join('');
  }
  
  function renderInitData() {
    const miniMenuHotkey = document.getElementById('mini-menu-hotkey');
    miniMenuHotkey.innerHTML = INIT_DATA.sKeyOpenCloseMenu;
    //static translations
    const perkSelectionTitle = document.getElementById("translation-perkSelectionTitle");
    perkSelectionTitle.innerHTML = `${INIT_DATA.translation.perkSelectionTitle}`;
    const availablePoints = document.getElementById("translation-availablePoints");
    availablePoints.innerHTML = `${INIT_DATA.translation.availablePoints}`;
  }

  const setAppVisible = (() => {
    const app = document.getElementById('app');
    return () => {
      app.classList.remove("hidden");
      UI_STATE.isAppVisible = true;
    }
  })();

  // ===== EVENTS =====
  function attachEvents() {
    const minimizeBtn = document.getElementById('minimize-btn');
    minimizeBtn.addEventListener("click", ()=>{
      window.PrismaUIInvokeMinimizeView();
      window.PrismaUIMinimizeView("ok");  
    });

    document.querySelectorAll(".perk-card-container").forEach((card,index_container) => {
        const interactiveCard = card.querySelector(".perk-card-interactive");
        const frontCard = card.querySelector(".card-front");
        const flipBtn = card.querySelector(".flip-btn");
        if (flipBtn){
          flipBtn.addEventListener("click", () => {
            if(!STORES.CARD_STORE.isTimeoutRunning) {
              STORES.CARD_STORE.startTimeout(()=>{frontCard.classList.toggle("card-hide")},600)
              interactiveCard.classList.toggle("flip");
            }
          });
        }

        card.querySelectorAll(".select-btn").forEach(btn=>{
          btn.addEventListener("click",()=>{
            //to make some consistancy fo rerenders 
            if(!UI_STATE.isSelectBtnLocked){
              window.PrismaUISelectPerkIndex(index_container);
              UI_STATE.isSelectBtnLocked = true;
            }
          })
        })
    });

  }

function updatePerkCount(count) {
  const perkCount = document.getElementById("mini-perk-count");
  const miniPerkCount = document.getElementById("perk-count");
  perkCount.innerHTML = `${count}`;
  miniPerkCount.innerHTML = `${count}`;
}
// ===== PrismaUI =====
// C++ to JS
window.PrismaUIUpdatePerksData = (data) => {
  const {chosenPerks,perkCount} = data;
  renderPerkGrid(chosenPerks);
  updatePerkCount(perkCount);
  attachEvents();
  // got new data -> make select btns active
  UI_STATE.isSelectBtnLocked = false;
  return "ok";
};
window.PrismaUIInvokeMinimizeView = (() => {
  const perkMenu = document.getElementById("perk-menu");
  const miniMenu = document.getElementById("mini-menu");
  return () => {
    perkMenu.classList.add("closed");
    miniMenu.classList.add("opened");
    return "ok";
  }
})();

window.PrismaUIInvokeMaximizeView = (() => {
  const perkMenu = document.getElementById("perk-menu");
  const miniMenu = document.getElementById("mini-menu");
  return () => {
    perkMenu.classList.remove("closed");
    miniMenu.classList.remove("opened");
    return "ok";
  }
})();

window.PrismaUILoadInitialData = (initData) =>{
  Object.entries(initData).forEach(([key,val])=>{
    INIT_DATA[key] = val;
  });

  renderInitData();
  setAppVisible();
  return "ok";
}
// JS to C++ 
// window.PrismaUIMinimizeView 
// window.PrismaUISelectPerkIndex 

// =====TEST======
// const testChosenPerks = {"chosenPerks":[{"actorValue":"Alchemy","cost":0.0,"description":"Potions and poisons you make are 20% stronger.","maxRank":5,"name":"Alchemist","nextPerks":[{"actorValue":"Alchemy","cost":20.0,"description":"Potions you mix that restore Health, Magicka or Stamina are 25% more powerful.","maxRank":1,"name":"Physician","nextPerks":[{"actorValue":"Alchemy","cost":30.0,"description":"Poisons you mix are 25% more effective.","maxRank":1,"name":"Poisoner","nextPerks":[],"thisRank":1}],"thisRank":1}],"thisRank":1},{"actorValue":"Enchanting","cost":0.0,"description":"New enchantments are 20% stronger.","maxRank":5,"name":"Enchanter","nextPerks":[{"actorValue":"Enchanting","cost":20.0,"description":"Soul gems provide extra magicka for recharging.","maxRank":1,"name":"Soul Squeezer","nextPerks":[],"thisRank":1},{"actorValue":"Enchanting","cost":50.0,"description":"Skill enchantments on armor are 25% stronger.","maxRank":1,"name":"Insightful Enchanter","nextPerks":[],"thisRank":1},{"actorValue":"Enchanting","cost":30.0,"description":"Fire enchantments on weapons and armor are 25% stronger.","maxRank":1,"name":"Fire Enchanter","nextPerks":[],"thisRank":1}],"thisRank":1},{"actorValue":"Block","cost":0.0,"description":"Blocking is 20% more effective.","maxRank":5,"name":"Shield Wall","nextPerks":[{"actorValue":"Block","cost":30.0,"description":"Arrows that hit the shield do no damage.","maxRank":1,"name":"Deflect Arrows","nextPerks":[{"actorValue":"Block","cost":50.0,"description":"Blocking with a shield reduces incoming fire, frost, and shock damage by 50%.","maxRank":1,"name":"Elemental Protection","nextPerks":[],"thisRank":1}],"thisRank":1},{"actorValue":"Block","cost":30.0,"description":"Time slows down if you are blocking during an enemy's power attack.","maxRank":1,"name":"Quick Reflexes","nextPerks":[],"thisRank":1},{"actorValue":"Block","cost":30.0,"description":"Able to do a power bash.","maxRank":1,"name":"Power Bash","nextPerks":[],"thisRank":1}],"thisRank":1},{"actorValue":"LightArmor","cost":0.0,"description":"Increase armor rating for Light armor by 20%.","maxRank":5,"name":"Agile Defender","nextPerks":[{"actorValue":"LightArmor","cost":30.0,"description":"25% Armor bonus if wearing all Light Armor: head, chest, hands, feet.","maxRank":1,"name":"Custom Fit","nextPerks":[],"thisRank":1}],"thisRank":1},{"actorValue":"Speech","cost":0.0,"description":"Buying and selling prices are 10% better.","maxRank":5,"name":"Haggling","nextPerks":[{"actorValue":"Speech","cost":30.0,"description":"Can bribe guards to ignore crimes.","maxRank":1,"name":"Bribery","nextPerks":[],"thisRank":1},{"actorValue":"Speech","cost":30.0,"description":"10% better prices with the opposite sex.","maxRank":1,"name":"Allure","nextPerks":[],"thisRank":1}],"thisRank":1}],"perkCount":2}
// testChosenPerks.chosenPerks.length = 4
// window.PrismaUIUpdatePerksData(testChosenPerks);
// setAppVisible();
