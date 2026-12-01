/**
 * Canary - A free and open-source MMORPG server emulator
 * Copyright (©) 2019–present OpenTibiaBR <opentibiabr@outlook.com>
 * Repository: https://github.com/opentibiabr/canary
 * License: https://github.com/opentibiabr/canary/blob/main/LICENSE
 * Contributors: https://github.com/opentibiabr/canary/graphs/contributors
 * Website: https://docs.opentibiabr.com/
 */

#pragma once

#include "database/database.hpp"
#include "declarations.hpp"
#include "lib/di/container.hpp"

class IOMarket {
public:
	IOMarket() = default;

	static IOMarket &getInstance() {
		return inject<IOMarket>();
	}

	static MarketOfferList getActiveOffers(MarketAction_t action);
	static MarketOfferList getActiveOffers(MarketAction_t action, uint16_t itemId, uint8_t tier);
	static MarketOfferList getOwnOffers(MarketAction_t action, uint32_t playerId);
	static HistoryMarketOfferList getOwnHistory(MarketAction_t action, uint32_t playerId);

	static void processExpiredOffers(const DBResult_ptr &result, bool);
	static void checkExpiredOffers();

	static uint32_t getPlayerOfferCount(uint32_t playerId);
	static MarketOfferEx getOfferByCounter(uint32_t timestamp, uint16_t counter);

	static void createOffer(uint32_t playerId, MarketAction_t action, uint32_t itemId, uint16_t amount, uint64_t price, uint8_t tier, bool anonymous);
	// Taryryi World: oferta com os atributos do item (itens forjados) e uma descricao mostrada junto do nome do vendedor
	static void createOffer(uint32_t playerId, MarketAction_t action, uint32_t itemId, uint16_t amount, uint64_t price, uint8_t tier, bool anonymous, const std::string &attrs, const std::string &desc, uint32_t feeBp = 0);
	static uint32_t getOfferFeeBp(uint32_t offerId);
	// Taryryi World: custo de venda em Mithril (centesimos de %, arredondado para cima)
	static uint32_t taryryiFeeCoins(uint32_t amount, uint32_t feeBp) {
		return static_cast<uint32_t>((static_cast<uint64_t>(amount) * feeBp + 9999) / 10000);
	}
	static void creditTreasuryCoins(uint32_t coins);
	// Taryryi World: registro de vendas para o CARISMA (origem 1 = Market, 3 = compra de NPC, 4 = venda para NPC)
	static void logTaryryiTrade(uint32_t playerId, uint32_t otherId, uint64_t value, uint8_t origin);
	static std::string getOfferAttributes(uint32_t offerId);
	// Taryryi World: custo de venda vai para o banco do personagem do jogo
	static void creditTreasury(uint64_t amount);
	static void acceptOffer(uint32_t offerId, uint16_t amount);
	static void deleteOffer(uint32_t offerId);

	static void appendHistory(uint32_t playerId, MarketAction_t type, uint16_t itemId, uint16_t amount, uint64_t price, time_t timestamp, uint8_t tier, MarketOfferState_t state);
	static bool moveOfferToHistory(uint32_t offerId, MarketOfferState_t state);

	void updateStatistics();

	using StatisticsMap = std::map<uint16_t, std::map<uint8_t, MarketStatistics>>;
	StatisticsMap getPurchaseStatistics() const;
	StatisticsMap getSaleStatistics() const;
	struct StatisticsSnapshot {
		std::optional<MarketStatistics> purchase;
		std::optional<MarketStatistics> sale;
	};
	StatisticsSnapshot getStatistics(uint16_t itemId, uint8_t tier) const;

	static uint8_t getTierFromDatabaseTable(const std::string &string);

private:
	// [uint16_t = item id, [uint8_t = item tier, MarketStatistics = structure of the statistics]]
	StatisticsMap purchaseStatistics;
	StatisticsMap saleStatistics;
	mutable std::mutex statisticsMutex;
};
